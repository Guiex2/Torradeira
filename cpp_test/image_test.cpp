#include <iostream>
#include <fstream>
#include "LinkedList.h"
using namespace std;


struct Position{
  unsigned char y;
  unsigned char x;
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


unsigned char hysteresis[320][240];
//image axis are top to bottom and left to right
Directions priority_matrix[8] = {{-1,1},{-1,0},{1,-1},{-1,-1},{1,-1},{1,0},{1,1},{0,1}};// = {{5,6,7},{4,-1,8},{3,2,1}};

void fill_matrix_zeros(unsigned char hysteresis[320][240]){
  for ( int i =0; i < 320; i++){
    for ( int j =0; j < 240; j++){
      hysteresis[i][j] = 0;
  
    }
  }
}

void fill_matrix(unsigned char hysteresis[320][240]){
    int i = 110;
    for ( int j =0; j < 240; j++){
        hysteresis[i][j] = 1;

    }
    i = 220;
    for ( int j =0; j < 240; j++){
        hysteresis[i][j] = 1;

    }
    int j = 110;
    for ( int i =0; i < 320; i++){
        hysteresis[i][j] = 1;

    }

    j = 220;
    for ( int i =0; i < 320; i++){
        hysteresis[i][j] = 1;

    }
}


void find_contours(unsigned char hysteresis[320][240], LinkedList<Linked_position*>& contour ){
  int x_cont, y_cont = 0;
  int last_contour_index =0;
  bool contour_found = false;
  for ( int i = 0; i < 320; i++){
    for ( int j = 0; j < 240; j++){
      // if a valid point is found try to to connect it with neighbours
      if (hysteresis[i][j] == 1){
        cout<<" found a contour"<<endl;
        //0x03 = used contour
        hysteresis[i][j] = 3;
        contour_found = true;
        Linked_position *new_initial_contour = new Linked_position();
        y_cont = i;
        x_cont = j;
        new_initial_contour->position.x = char(j);
        cout<<" antigamente " <<int(new_initial_contour->position.x)<<endl;
        new_initial_contour->position.y = i;
        new_initial_contour->sub_contour->add(0);
        contour.add(new_initial_contour);
        last_contour_index = contour.size() -1;
        cout <<"dead";
        while(contour_found == true){
          //checking valid neighbours using priority matrix
          for (int k =0 ; k< 8; k++){
            //cout<<"alo amigo "<< k << endl;
            if ((y_cont+priority_matrix[k].y) >0 && (x_cont+priority_matrix[k].x) >0 ){
              if (hysteresis[y_cont+priority_matrix[k].y][x_cont+priority_matrix[k].x] == 1){
                hysteresis[y_cont+priority_matrix[k].y][x_cont+priority_matrix[k].x] = 3;
                //cout<<"achei" <<endl;
                cout <<" temos " << contour.size()<< endl;
                //cout <<" tentei usar " << int(contour.get(last_contour_index).position.x)<< endl;
                //cout <<" last added " << contour.get(last_contour_index).sub_contour.get(0);
                contour.get(last_contour_index)->sub_contour->add(k);
                //cout <<"non ad "<<endl;
                x_cont = x_cont+priority_matrix[k].x;
                y_cont = y_cont+priority_matrix[k].y;
                break;
              }
            }
          }
          cout <<" vazeis "<<endl;
          Linked_position *last_contour = new Linked_position;
          last_contour->position.x = j;
          last_contour->position.y = i;
          last_contour->sub_contour->add(9);
          contour.add(last_contour);
          contour_found = false;
        }
        cout<<"wah";
      }
      
  
    }
  }
}

int main()
{
    LinkedList<Linked_position*> contour;

    // Linked_class *pot = new Linked_class();
    // cout<<" createad a pointer"<<endl;
    // pot->linked_list->add(0);
    // cout<<" first add"<<endl;
    // test_l.add(pot);
    // cout <<"list list test ";
    // cout<<test_l.get(0)->linked_list->get(0) <<endl;

    fill_matrix_zeros(hysteresis);
    fill_matrix(hysteresis);
    find_contours(hysteresis, contour);
    cout<<" dedo";
    for(int i =0; i < 320; i++){
      for(int y =0; y < 240; y++){        
        cout << int(hysteresis[i][y])<< " ";
      }
    }
    for (int i =contour.size(); i >=0 ; i--){
        delete contour.get(i);
    }
    //ofstream MyFile("filename.txt");
    //cout<<"a"<<endl;

    // for (int i =0; i< contour.size(); i++){
    //   cout << contour.get(i).position.x <<endl;
    // }

}