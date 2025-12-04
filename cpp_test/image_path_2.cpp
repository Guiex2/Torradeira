#include <iostream>
#include <fstream>
#include "LinkedList.h"
#include <cmath>
using namespace std;
//Define pins to control the H bridge

//Define pins for the relay

// Define pins for the stepper motor coils
const int coil_A_1 = 23;
const int coil_A_2 = 22;
const int coil_A_3 = 19;
const int coil_A_4 = 18;

const int relay_sw = 32;

const int coil_B_1 = 33;
const int coil_B_2 = 25;
const int coil_B_3 = 26;
const int coil_B_4 = 27;

const int H_enable = 14;
const int H_in1 = 12;
//gnd
const int H_in2 = 13;


#define vry 0  // baixo high, cima low
#define vrx 2  // equerda high, direita low
#define sw 15   // 255, 0

// Define the steps for a full rotation (depends on your stepper motor)
const int stepsPerRevolution = 2048;
char motorA_step = 0;
char motorB_step = 0;
int delays = 5;  // aka motor speed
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
Directions priority_matrix_neg[8] = {{-1,-1},{-1,0},{1,1},{-1,1},{1,1},{1,0},{1,-1},{0,-1}};// = {{5,6,7},{4,-1,8},{3,2,1}};

void fill_matrix_zeros(unsigned char hysteresis[240][320]){
  for ( int i =0; i < 240; i++){
    for ( int j =0; j < 320; j++){
      hysteresis[i][j] = 0;
  
    }
  }
}
void fill_matrix(unsigned char hyteresis[240][320]){
 int i,j=0;
 j=110;
 for(i=0; i< 320;i++) {
   hyteresis[j][i]=1;
 }
 j=220;
 for(i=0; i< 320;i++) {
   hyteresis[j][i]=1;
 }
 i=110;
 for(j=0; j< 240;j++) {
   hyteresis[j][i]=1;
 }
 i=220;
 for(j=0; j< 240;j++) {
   hyteresis[j][i]=1;
 }
}

// void fill_matrix_serial(unsigned char hysteresis[240][320]){
//   int y, x, input =0;
//   bool hysteresis_completed = false;
//   while(not(hysteresis_completed)){
//     if (Serial.available()>0){
//       input = Serial.read();
//       if (input >=1){
//         hysteresis[y][x] = 0x01;
//       }
//       if (x >= 319 && y >=239){
//         hysteresis_completed = true;
//         return;
//       } else if (x >= 319){
//         y++;
//         x = 0;
//       }

//     }
//   }
// }
void swap_huff(int swap_a, int swap_b, int swap_index, LinkedList<Linked_position*>&contours, bool backwards = false){
  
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
  
}

int get_closest(int initial_y, int initial_x, int initial_index, LinkedList<Linked_position*>& contours){
  Linked_position *starting_point = nullptr;
  starting_point = contours.get(initial_index);
  //cout << pow(initial_y-starting_point->position->y,2);
  int distance = (sqrt(pow(initial_y-starting_point->position.y,2) + pow(initial_x-starting_point->position.x,2)));
	int temp_distance, closest_i;
	closest_i = initial_index;
	for( int i = initial_index+1; i < contours.size(); i++){
		temp_distance =sqrt(pow(initial_y-contours.get(i)->position.y,2) + pow(initial_x-contours.get(i)->position.x,2));
		if (temp_distance < distance){
			distance = temp_distance;
			closest_i = i;
		}
	}
  
  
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
            //
            if ((y_cont+priority_matrix[k].y) >0 && (x_cont+priority_matrix[k].x) >0 && (y_cont+priority_matrix[k].y) < 240 && (x_cont+priority_matrix[k].x) < 320){
              if (hysteresis[y_cont+priority_matrix[k].y][x_cont+priority_matrix[k].x] == 0x01){
                // 
                hysteresis[y_cont+priority_matrix[k].y][x_cont+priority_matrix[k].x] = 0x03;
                //
                //
                //
                //
                contour.get(last_contour_index)->sub_contour->add(k+1);
                //
                x_cont = x_cont+priority_matrix[k].x;
                y_cont = y_cont+priority_matrix[k].y;
                cout << "k value";
                cout << k<< endl;

                cout << "x cont ";
                cout << x_cont;
                cout << " y cont ";
                cout << y_cont<< endl;
                break;
              }
            }
            if( k ==7 ){
              contour_found = false;
            }
          }
        }
        
        Linked_position *last_contour = new Linked_position;
        last_contour->position.x = x_cont;
        last_contour->position.y = y_cont;
        last_contour->sub_contour->add(9);
        contour.add(last_contour);
      
      }
      
  
    }
  }
}
// do the next step
void step(int delays, char motor, char &motor_step, bool positive){
  if (positive){
    if (motor_step !=3){
      motor_step++;
    } else{
      motor_step = 0;
    }
  } else{
    if (motor_step != 0){
      motor_step--;
    } else {
      motor_step = 3;
    }
  }
}

bool button_pressed = false;
unsigned long time_0, time_1, hold_ms = 0;

void go_to_pos(int image_dilatation, int& current_x, int& current_y, int next_x, int next_y){
  int temp_dilatation = 0;
  int printing_speed =5;
  // cout << "from ";
  // cout << current_x;
  // cout << " ";
  // cout << current_y;
  // cout << " to ";
  // cout << next_x;
  // cout << " ";
  // cout << next_y;
  
  while(current_x != next_x || current_y != next_y){
    // cout << "current x ";
    // cout << current_x;
    // cout << " goal ";
    // cout << next_x;
    // cout << " current y ";
    // cout << current_y;
    // cout << " goal ";
    // cout << next_y;
    // cout << " temp dilatation ";
    // cout << temp_dilatation;
    temp_dilatation++;
    if(current_x < next_x){
      if (temp_dilatation == image_dilatation ){
        current_x++;
      }
      step(printing_speed, 'A', motorA_step, true);
    }else if (current_x > next_x){
      if (temp_dilatation == image_dilatation ){
        current_x--;
      }
      step(printing_speed, 'A', motorA_step, false);
    }
    if(current_y < next_y){
      if (temp_dilatation == image_dilatation ){
        current_y++;
      }
      step(printing_speed, 'B', motorB_step, true);
    }else if (current_y > next_y){
      if (temp_dilatation == image_dilatation ){
        current_y--;
      }
      step(printing_speed, 'B', motorB_step, false);
    }
    
    if (temp_dilatation == image_dilatation ){
        //cout << "count ";
        temp_dilatation = 0;
    }
  }
}

// void blower_state (bool start_stop){
//   if (start_stop == false) {  // turning off
//     digitalWrite(relay_sw, HIGH);
//     delay(1500);
//     digitalWrite(relay_sw, LOW);
//   } else if (start_stop == true) {  // turning on
//     digitalWrite(relay_sw, HIGH);
//     delay(300);
//     digitalWrite(relay_sw, LOW);
//   }
// }

void toast_bread(LinkedList<Linked_position*>& contour, int image_dilatation){
  int current_x, current_y;
  current_x = 0;
  current_y = 240;
  int next_x, next_y;
  go_to_pos(image_dilatation, current_x, current_y, contour.get(0)->position.x, contour.get(0)->position.y);
  //cout << "starting blower";
  //delay(10000);
  for(int i = 0 ;i < contour.size(); i = i + 2){
    if (contour.get(i)->sub_contour->get(0) == 9){
    //   cout << "new"<<endl;
      for(int j = contour.get(i+1)->sub_contour->size()-1 ; j >=0; j--){
        //subtract one to go from real priority to matrix
        // cout << "inverse k ";
        // cout << contour.get(i+1)->sub_contour->get(j);
        // cout << "x ";
        // cout << current_x;
        // cout << " y ";
        // cout << current_y<<endl;
        next_x = current_x+int(priority_matrix_neg[contour.get(i+1)->sub_contour->get(j)-1].x);
        next_y = current_y+ int(priority_matrix_neg[contour.get(i+1)->sub_contour->get(j)-1].y);
        go_to_pos(image_dilatation, current_x, current_y, next_x, next_y);
      }
    }else{
    //   cout << "new"<<endl;
      for(int j = 1; j < contour.get(i)->sub_contour->size(); j++){
        
        // cout << "x ";
        // cout << current_x;
        // cout << " y ";
        // cout << current_y<<endl;
        // cout << " k ";
        // cout << contour.get(i)->sub_contour->get(j);
        next_x = current_x+int(priority_matrix[contour.get(i)->sub_contour->get(j)-1].x);
        next_y = current_y+ int(priority_matrix[contour.get(i)->sub_contour->get(j)-1].y);
        go_to_pos(image_dilatation, current_x, current_y, next_x, next_y);
      }
    }
    if (i+2< contour.size()){
      // fan_state(false);
      cout<<"contours size is" << contour.size() << " i is "<<(i+2)<<endl;
      cout << "im ";
      cout << current_x;
      cout << " ";
      cout << current_y;
      cout << " need to go to ";
      cout << contour.get(i+2)->position.x;
      cout << " ";
      cout << contour.get(i+2)->position.y<<endl;
  
      go_to_pos(image_dilatation, current_x, current_y, contour.get(i+2)->position.x, contour.get(i+2)->position.y);
    }   
  }

}

int main()
{
    LinkedList<Linked_position*> contour = LinkedList<Linked_position*>();
    cout << "define pointer";
    fill_matrix_zeros(hysteresis);
    cout << "matrix with zero";
    fill_matrix(hysteresis);
    cout << "matrix with drawing";
    find_contours(hysteresis, contour);
    cout << "contours found "<<endl;
    for (int i=0; i< contour.size();i++){
      cout << "x ";
      cout << contour.get(i)->position.x;
      cout << "y ";
      cout << contour.get(i)->position.y <<endl;
    }    
    huffman_sort(contour);
    cout << "contours sorted";
    for (int i=0; i< contour.size();i++){
      cout << "x ";
      cout << contour.get(i)->position.x;
      cout << "y ";
      cout << contour.get(i)->position.y;
    }   
    cout << "waiting for input signal";
    //set_starting_point();
    cout << "input signal received";

    //2048 steps per rotation, 1,5cm rotor diameter -> 1,5*PI/2048 = 0,0023 cm per step
    //a normal bread is around 9x9cm so the canvas is 8x8cm
    //so dilataion would be 8/(0,0023*320) ~=11
    int image_dilatation = 11; 
    cout << "toasting bread";
    toast_bread(contour,image_dilatation);
    cout<<"bread toasted";
    for (int i =contour.size(); i >=0 ; i--){
        delete contour.get(i);
    }

}


