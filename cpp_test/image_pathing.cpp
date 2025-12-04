#include <iostream>
#include <fstream>
#include "LinkedList.h"
#include <cmath>
using namespace std;


struct Position{
  int y;
  int x;
};
struct Directions{
  char y;
  char x;
};

class Linked_position {
    public:
        Position position;
        LinkedList<unsigned char> *sub_contour;
    Linked_position() {
        sub_contour = new LinkedList<unsigned char>();
    }
    ~Linked_position() {
        delete sub_contour;
    }
};



unsigned char hysteresis[240][320];
//image axis are top to bottom and left to right
//remeber y axis is poiting top to bottom, so y in priority matrix is multiplied by -1
Directions priority_matrix[8] = {{1,1},{1,0},{-1,-1},{1,-1},{-1,-1},{-1,0},{-1,1},{0,1}};// = {{5,6,7},{4,-1,8},{3,2,1}};

void fill_matrix_zeros(unsigned char hysteresis[240][320]){
  for ( int i =0; i < 240; i++){
    for ( int j =0; j < 320; j++){
      hysteresis[i][j] = 0;
  
    }
  }
}

void fill_matrix(unsigned char hysteresis[240][320]){
    int i = 110;
    for ( int j =0; j < 320; j++){
        hysteresis[i][j] = 1;

    }
    i = 220;
    for ( int j =0; j < 320; j++){
        hysteresis[i][j] = 1;

    }
    int j = 110;
    for ( int i =0; i < 240; i++){
        hysteresis[i][j] = 1;

    }

    j = 220;
    for ( int i =0; i < 240; i++){
        hysteresis[i][j] = 1;

    }
}
void swap_huff(int swap_a, int swap_b, int swap_index, LinkedList<Linked_position*>&contours, bool backwards = false){
  cout <<"swapping " <<swap_a <<" and "<< swap_b <<" with "<< swap_index <<" and "<< swap_index+1<<endl;
	Linked_position *item_a, *item_b, *item_c, *item_d = nullptr;
  item_a = contours.get(swap_a);
  item_b = contours.get(swap_b);
  item_c = contours.get(swap_index);
  item_d = contours.get(swap_index+1);
  if (swap_a == swap_index){
    return;
  } else if (swap_a == swap_index +1 ){
    contours.set(swap_index, item_a);
    contours.set(swap_index+1, item_b);
  } else if (not(backwards)){
    contours.set(swap_index, item_a);
    contours.set(swap_index+1, item_b);
    contours.set(swap_a, item_c);
    contours.set(swap_b, item_d);
  } else{
    contours.set(swap_index, item_a);
    contours.set(swap_index+1, item_b);
    contours.set(swap_b, item_c);
    contours.set(swap_a, item_d);
  }
  cout<<"now contours is:" ;
  for (int i =0; i <contours.size(); i++){
    cout<<" y "<< contours.get(i)->position.y<< " x " << contours.get(i)->position.x;
  }
  cout<<endl;
}

int get_closest(int initial_y, int initial_x, int initial_index, LinkedList<Linked_position*>& contours){
  Linked_position *starting_point = nullptr;
  starting_point = contours.get(initial_index);
  cout<<"initial index is "<< initial_index<<endl;
  int distance = (sqrt(pow(initial_y-starting_point->position.y,2) + pow(initial_x-starting_point->position.x,2)));
  cout<<"from point " <<initial_y <<" "<< initial_x <<" ";
  cout <<"to "<< starting_point->position.y <<" "<< starting_point->position.x;
  cout<<" distance is " << distance<<endl;
	int temp_distance, closest_i;
	closest_i = initial_index;
	for( int i = initial_index+1; i < contours.size(); i++){
		temp_distance =sqrt(pow(initial_y-contours.get(i)->position.y,2) + pow(initial_x-contours.get(i)->position.x,2));
		if (temp_distance < distance){
			distance = temp_distance;
			closest_i = i;
		}
	}
  cout<< "closest is "<<  closest_i <<endl;
  cout<<" yx values are " << contours.get(closest_i)->position.y <<" "<< contours.get(closest_i)->position.x <<endl;
  return closest_i;
}
void huffman_sort(LinkedList<Linked_position*>& contours){
	// get the starting point, that should be close to the bottom left size of image
	//(Max y and lowest x)
  int closest_i = get_closest(239, 0, 0, contours);
	int sorted_index = -1;
  //end sub_contour was chosen
  if (contours.get(closest_i)->sub_contour->get(0) == 9){
    swap_huff(closest_i, closest_i-1, 0, contours, true);
  } else {
    swap_huff(closest_i, closest_i+1, 0, contours, false);
  }
  sorted_index += 2;
  //reorder according to closest current distance
  while(sorted_index+1 < contours.size()){
    int last_x = contours.get(sorted_index)->position.x;
    int last_y = contours.get(sorted_index)->position.y;
    closest_i = get_closest(last_y, last_x, sorted_index+1, contours);
    if (contours.get(closest_i)->sub_contour->get(0) == 9){
      swap_huff(closest_i, closest_i-1, sorted_index+1, contours, true );
    } else {
      swap_huff(closest_i, closest_i+1, sorted_index+1, contours, false);
    }
    sorted_index += 2;
  }
	//reorder list
	
}


void find_contours(unsigned char hysteresis[240][320], LinkedList<Linked_position*>& contour ){
  int x_cont, y_cont = 0;
  int last_contour_index =0;
  bool contour_found = false;
  for ( int i = 0; i < 240; i++){
    for ( int j = 0; j < 320; j++){
      // if a valid point is found try to to connect it with neighbours
      if (hysteresis[i][j] == 0x01){
        cout<<" found a contour its in "<< i << " " << j << " with value " <<int(hysteresis[i][j]) <<endl;
        cout <<"current size "<< contour.size()<<endl;
        //0x03 = used contour
        hysteresis[i][j] = 0x03;
        contour_found = true;
        Linked_position *new_initial_contour = new Linked_position();
        y_cont = i;
        x_cont = j;
        new_initial_contour->position.x = j;
        new_initial_contour->position.y = i;
        new_initial_contour->sub_contour->add(0);
        contour.add(new_initial_contour);
        last_contour_index = contour.size() -1;
        while(contour_found == true){
          //checking valid neighbours using priority matrix
          for (int k =0 ; k< 8; k++){
            //cout<<"alo amigo "<< k << endl;
            if ((y_cont+priority_matrix[k].y) >0 && (x_cont+priority_matrix[k].x) >0 && (y_cont+priority_matrix[k].y) < 240 && (x_cont+priority_matrix[k].x) < 320){
              if (hysteresis[y_cont+priority_matrix[k].y][x_cont+priority_matrix[k].x] == 0x01){
                // cout <<" painted " << x_cont<< " "<< y_cont;
                hysteresis[y_cont+priority_matrix[k].y][x_cont+priority_matrix[k].x] = 0x03;
                //cout<<"achei" <<endl;
                //cout <<" temos " << contour.size()<< endl;
                //cout <<" tentei usar " << int(contour.get(last_contour_index).position.x)<< endl;
                //cout <<" last added " << contour.get(last_contour_index).sub_contour.get(0);
                contour.get(last_contour_index)->sub_contour->add(k+1);
                //cout <<"non ad "<<endl;
                x_cont = x_cont+priority_matrix[k].x;
                y_cont = y_cont+priority_matrix[k].y;
                break;
              }
            }
            if( k ==7 ){
              contour_found = false;
            }
          }
        }
        cout <<" vazeis "<<endl;
        Linked_position *last_contour = new Linked_position;
        last_contour->position.x = x_cont;
        last_contour->position.y = y_cont;
        last_contour->sub_contour->add(9);
        contour.add(last_contour);
      
      }
      
  
    }
  }
}


LinkedList<Linked_position*> contour = LinkedList<Linked_position*>();
int main()
{
    int a,b,c =0;
    fill_matrix_zeros(hysteresis);
    fill_matrix(hysteresis);
    find_contours(hysteresis, contour);
    cout<<" beginning and ending points are:"<<endl;
    for (int i =0; i < contour.size(); i++){
      if (contour.get(i)->sub_contour->get(0) !=9 ){
        cout<<" from position " << i << " xy:";
        cout << int(contour.get(i)->position.x) << " "<< int(contour.get(i)->position.y);
        // cout <<" path is: ";
        // for ( int j =0 ; j < contour.get(i)->sub_contour->size(); j++){
        //   cout <<int(contour.get(i)->sub_contour->get(j)) <<" ";
        // }
          cout <<endl;
      } else{
        cout <<" to  position " << i << " xy:";
        cout << int(contour.get(i)->position.x) << " "<< int(contour.get(i)->position.y) <<endl;
      }
    }
    huffman_sort(contour);
    cout<<" beginning and ending points are:"<<endl;
    for (int i =0; i < contour.size(); i++){
      if (contour.get(i)->sub_contour->get(0) !=9 ){
        cout<<" from position " << i << " xy:";
        cout << int(contour.get(i)->position.x) << " "<< int(contour.get(i)->position.y);
        // cout <<" path is: ";
        // for ( int j =0 ; j < contour.get(i)->sub_contour->size(); j++){
        //   cout <<int(contour.get(i)->sub_contour->get(j)) <<" ";
        // }
          cout <<endl;
      } else{
        cout <<" to  position " << i << " xy:";
        cout << int(contour.get(i)->position.x) << " "<< int(contour.get(i)->position.y) <<endl;
      }
    }
    for (int i =contour.size(); i >=0 ; i--){
        delete contour.get(i);
    }
    // for(int i =0; i < 320; i++){
    //   for(int y =0; y < 240; y++){        
    //     cout << int(hysteresis[i][y])<< " ";
    //   }
    // }
    //ofstream MyFile("filename.txt");
    //cout<<"a"<<endl;

    // for (int i =0; i< contour.size(); i++){
    //   cout << contour.get(i).position.x <<endl;
    // }

}