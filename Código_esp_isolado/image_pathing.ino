#include <LinkedList.h>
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
  unsigned char y;
  int x;
};
struct Directions{
  int y;
  int x;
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




//image axis are top to bottom and left to right
//remeber y axis is poiting top to bottom, so y in priority matrix is multiplied by -1
Directions priority_matrix[8] = {{1,1},{1,0},{-1,-1},{1,-1},{-1,-1},{-1,0},{-1,1},{0,1}};// = {{5,6,7},{4,-1,8},{3,2,1}};
Directions priority_matrix_neg[8] = {{-1,-1},{-1,0},{1,1},{-1,1},{1,1},{1,0},{1,-1},{0,-1}};// = {{5,6,7},{4,-1,8},{3,2,1}};

void fill_matrix_zeros(unsigned char hysteresis[120][160]){
  for ( int i =0; i < 120; i++){
    for ( int j =0; j < 160; j++){
      hysteresis[i][j] = 0;
  
    }
  }
}
void fill_matrix(unsigned char hysteresis[120][160]){
 int i,j=0;
 j=110;
 for(i=0; i< 160;i++) {
   hysteresis[j][i]=1;
 }
 j=220;
 for(i=0; i< 160;i++) {
   hysteresis[j][i]=1;
 }
 i=110;
 for(j=0; j< 120;j++) {
   hysteresis[j][i]=1;
 }
 i=220;
 for(j=0; j< 120;j++) {
   hysteresis[j][i]=1;
 }
}

void fill_matrix_serial(unsigned char hysteresis[120][160]){
  int y, x, input =0;
  y=0;
  x=0;
  bool hysteresis_completed = false;
  while(not(hysteresis_completed)){
    if (Serial.available()>0){
      input = Serial.read();
      if (input-'0' ==1){
        hysteresis[y][x] = 0x01;
        
      }else if(input  -'0' ==2 ){
        Serial.print("x ");
        Serial.print(x);
        Serial.print("y ");
        Serial.println(y);
      }
      if(y == (120-1)){
        Serial.println(x);
      }
      if (x >= (160-1) && y >=(120-1)){
        Serial.println("end matrix");
        hysteresis_completed = true;
        return;
      } else if (x >= (160-1)){
        Serial.println(y);
        y++;
        x = 0;
      }else {
        x++;
      }
      Serial.println("k");
      
    }
  }
}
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
  //Serial.println(pow(initial_y-starting_point->position->y,2));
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
  int closest_i = get_closest(120-1, 0, 0, contours);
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


void find_contours(unsigned char hysteresis[120][160], LinkedList<Linked_position*>& contour ){
  int x_cont, y_cont;
  x_cont=0;
  y_cont=0;
  int last_contour_index =0;
  bool contour_found = false;
  for ( int i = 0; i < 120; i++){
    Serial.println("search in line ");
    Serial.println(i);
    for ( int j = 0; j < 160; j++){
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
            Serial.print("checkin index ");
            Serial.print(y_cont+priority_matrix[k].y);
            Serial.print(" ");
            Serial.println(x_cont+priority_matrix[k].x);
            if ((y_cont+priority_matrix[k].y) >0 && (x_cont+priority_matrix[k].x) >0 && (y_cont+priority_matrix[k].y) < 120 && (x_cont+priority_matrix[k].x) < 160){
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

                
                break;
              }
            }
            if( k ==7 ){
              Serial.println(" no contour found");
              Serial.print("Free heap: ");
              Serial.println(esp_get_free_heap_size());
              contour_found = false;
            }
          }
        }
        
        Linked_position *last_contour = new Linked_position();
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
  if (motor_step == 0 ){
    if (motor == 'A') {
      digitalWrite(coil_A_1, HIGH);
      digitalWrite(coil_A_2, LOW);
      digitalWrite(coil_A_3, LOW);
      digitalWrite(coil_A_4, LOW);
    } else if (motor == 'B') {
      digitalWrite(coil_B_1, HIGH);
      digitalWrite(coil_B_2, LOW);
      digitalWrite(coil_B_3, LOW);
      digitalWrite(coil_B_4, LOW);
    }
  } else if (motor_step == 1){
    if (motor == 'A') {
      digitalWrite(coil_A_1, LOW);
      digitalWrite(coil_A_2, HIGH);
      digitalWrite(coil_A_3, LOW);
      digitalWrite(coil_A_4, LOW);
    } else if (motor == 'B') {
      digitalWrite(coil_B_1, LOW);
      digitalWrite(coil_B_2, HIGH);
      digitalWrite(coil_B_3, LOW);
      digitalWrite(coil_B_4, LOW);
    }
  } else if (motor_step == 2){
    if (motor == 'A') {
      digitalWrite(coil_A_1, LOW);
      digitalWrite(coil_A_2, LOW);
      digitalWrite(coil_A_3, HIGH);
      digitalWrite(coil_A_4, LOW);
    } else if (motor == 'B') {
      digitalWrite(coil_B_1, LOW);
      digitalWrite(coil_B_2, LOW);
      digitalWrite(coil_B_3, HIGH);
      digitalWrite(coil_B_4, LOW);
    }
  } else {
    if (motor == 'A') {
      digitalWrite(coil_A_1, LOW);
      digitalWrite(coil_A_2, LOW);
      digitalWrite(coil_A_3, LOW);
      digitalWrite(coil_A_4, HIGH);
    } else if (motor == 'B') {
      //Serial.print("running b");
      digitalWrite(coil_B_1, LOW);
      digitalWrite(coil_B_2, LOW);
      digitalWrite(coil_B_3, LOW);
      digitalWrite(coil_B_4, HIGH);
    }
  }
  delay(delays);  // Adjust this delay as needed to control speed
}

bool button_pressed = false;
unsigned long time_0, time_1, hold_ms = 0;

void set_starting_point(){
  // Read serial input
  

  bool start_flag = false;
  // If input is "cw", rotate the motor clockwise
  //Serial.println("Vrx_int");
  //Serial.println(Vrx_int);
  //Serial.println("Vry_int");
  //Serial.println(Vry_int);
  while(start_flag == false){
    int Vrx_int = analogRead(vrx);
    int Vry_int = analogRead(vry);
    int sw_int = analogRead(sw);
    // Serial.print("holding for");
    // Serial.println(hold_ms);
    // Analog watch
    if (Vry_int > (768 + 128)*4) {
      //Serial.println("Rotating clockwise motor A");
      //Serial.println(Vrx_int);
      step(delays, 'A', motorA_step, true);
    } else if (Vry_int < (256 - 128)*4) {
      //Serial.println("Rotating counterclockwise motor A");
      //Serial.println(Vrx_int);
      step(delays, 'A', motorA_step, false);
    }
    // If input is "ccw", rotate the motor counterclockwise

    if (Vrx_int > (768 + 128)*4) {
      //Serial.println("Rotating clockwise motor B");
      //Serial.println(Vry_int);
      step(delays, 'B', motorB_step, true);
    } else if (Vrx_int < (256 - 128)*4) {
      //Serial.println("Rotating counterclockwise motor B");
      //Serial.println(Vry_int);
      step(delays, 'B', motorB_step, false);
    }

    //Serial.print("sw_int ");
    //Serial.println(sw_int);

    if (sw_int ==0) {

      if (button_pressed = true) {
        time_0 = millis();
        hold_ms += time_0 - time_1;
      }

      button_pressed = true;
    } else if (sw_int > 100*4) {
      // click and hold to turn on and off the blower
      if (hold_ms > 500) {
        start_flag = true;
      } 
      hold_ms =0;
    }
    time_1 = millis();
  }
}

void go_to_pos(int image_dilatation, int printing_speed, int& current_x, int& current_y, int next_x, int next_y){
  int temp_dilatation = 0;
  // Serial.print("from ");
  // Serial.print(current_x);
  // Serial.print(" ");
  // Serial.print(current_y);
  // Serial.print(" to ");
  // Serial.print(next_x);
  // Serial.print(" ");
  // Serial.println(next_y);
  
  while(current_x != next_x || current_y != next_y){
    // Serial.print(" temp dilatation ");
    // Serial.println(temp_dilatation);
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
        //Serial.println("count ");
        temp_dilatation = 0;
    }
  }
}

void blower_state (bool start_stop){
  if (start_stop == false) {  // turning off
    digitalWrite(relay_sw, HIGH);
    delay(1500);
    digitalWrite(relay_sw, LOW);
  } else if (start_stop == true) {  // turning on
    digitalWrite(relay_sw, HIGH);
    delay(300);
    digitalWrite(relay_sw, LOW);
  }
}

void fan_state( bool start_stop){
  if (start_stop == true) {
    analogWrite(H_enable, 255);
  } else if(start_stop == false) {
    analogWrite(H_enable, 0);
  }
}
void toast_bread(LinkedList<Linked_position*>& contour, int image_dilatation){
  int current_x, current_y;
  current_x = 0;
  current_y = 120;
  int next_x, next_y;
  Serial.println("starting blower");
  blower_state(true);
  delay(45000);// wait for 45 seconds to heat up
  fan_state(false);
  go_to_pos(image_dilatation, 7, current_x, current_y, contour.get(0)->position.x, contour.get(0)->position.y);
  for(int i = 0 ;i < contour.size(); i = i + 2){
    fan_state(true);
    if (contour.get(i)->sub_contour->get(0) == 9){
      for(int j = contour.get(i+1)->sub_contour->size()-1 ; j >0; j--){
        //subtract one to go from real priority to matrix
        // Serial.print("inverse k ");
        // Serial.println(contour.get(i+1)->sub_contour->get(j));
        next_x = current_x+int(priority_matrix_neg[contour.get(i+1)->sub_contour->get(j)-1].x);
        next_y = current_y+ int(priority_matrix_neg[contour.get(i+1)->sub_contour->get(j)-1].y);
        if (j == contour.get(i+1)->sub_contour->size()-1){
          go_to_pos(image_dilatation, 30, current_x, current_y, next_x, next_y);
        }else {
          go_to_pos(image_dilatation, 15, current_x, current_y, next_x, next_y);
        }
      }
    }else{
      for(int j = 1; j < contour.get(i)->sub_contour->size(); j++){
        
        // Serial.print("pos current is x ");
        // Serial.print(current_x);
        // Serial.print(" y ");
        // Serial.println(current_y);
        // Serial.print(" k ");
        // Serial.println(contour.get(i)->sub_contour->get(j));
        next_x = current_x+priority_matrix[contour.get(i)->sub_contour->get(j)-1].x;
        next_y = current_y+priority_matrix[contour.get(i)->sub_contour->get(j)-1].y;
        // Serial.print("going to x");
        // Serial.print(next_x);
        // Serial.print(" y ");
        // Serial.println(next_y);
        if (j == 1){
          go_to_pos(image_dilatation, 30, current_x, current_y, next_x, next_y);
        }else{
          go_to_pos(image_dilatation, 15, current_x, current_y, next_x, next_y);
        }
      }
    }
    if ((i+2)< contour.size()){
      fan_state(false);
  
      go_to_pos(image_dilatation,7, current_x, current_y, contour.get(i+2)->position.x, contour.get(i+2)->position.y);
    }   
  }
  fan_state(false);
  go_to_pos(image_dilatation, 7, current_x, current_y, 0, 120);
  fan_state(true);
  blower_state(false);

}
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  // Set pins as outputs
  pinMode(coil_A_1, OUTPUT);
  pinMode(coil_A_2, OUTPUT);
  pinMode(coil_A_3, OUTPUT);
  pinMode(coil_A_4, OUTPUT);

  pinMode(coil_B_1, OUTPUT);
  pinMode(coil_B_2, OUTPUT);
  pinMode(coil_B_3, OUTPUT);
  pinMode(coil_B_4, OUTPUT);

  pinMode(relay_sw, OUTPUT);

  pinMode(H_enable, OUTPUT);
  pinMode(H_in1, OUTPUT);
  pinMode(H_in2, OUTPUT);

  // Initialize serial communication
  Serial.println("Stepper Motor Control");
  Serial.println("Use Joystick to move the motors");
  pinMode(vrx, INPUT);
  pinMode(vry, INPUT);
  pinMode(sw, INPUT);

  digitalWrite(relay_sw, LOW);
  digitalWrite(H_in2, LOW);
  digitalWrite(H_enable, HIGH);

  time_1 = millis();  
}

unsigned char hysteresis[120][160];
void loop()
{
    LinkedList<Linked_position*> contour = LinkedList<Linked_position*>();
    Serial.println("define pointer");
    fill_matrix_zeros(hysteresis);
    Serial.println("matrix with zero");
    //fill_matrix(hysteresis);
    fill_matrix_serial(hysteresis);
    Serial.println("matrix with drawing");
    find_contours(hysteresis, contour);
    Serial.println("contours found ");
    for (int i=0; i< contour.size();i++){
      Serial.print("x ");
      Serial.print(contour.get(i)->position.x);
      Serial.print("y ");
      Serial.println(contour.get(i)->position.y);
    }    
    huffman_sort(contour);
    Serial.println("contours sorted");
    for (int i=0; i< contour.size();i++){
      Serial.print("x ");
      Serial.print(contour.get(i)->position.x);
      Serial.print("y ");
      Serial.println(contour.get(i)->position.y);
    }   
    time_1 = millis();
    Serial.println("waiting for input signal");
    set_starting_point();
    Serial.println("input signal received");

    //2048 steps per rotation, 1,5cm rotor diameter -> 1,5*PI/2048 = 0,0023 cm per step
    //a normal bread is around 9,5x9,5cm, but we are using a wider type so its more like
    // like 11x11cm
    //so dilataion would be 11/(0,0023*160) ~=30
    int image_dilatation = 30; 
    Serial.println("toasting bread");
    toast_bread(contour,image_dilatation);
    Serial.println("bread toasted");
    for (int i =contour.size(); i >=0 ; i--){
        delete contour.get(i);
    }

}


