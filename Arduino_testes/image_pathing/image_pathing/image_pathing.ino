#include <LinkedList.h>

struct Position{
  unsigned char y;
  unsigned char x;
};
struct Directions{
  char y;
  char x;
};

struct Linked_position {
  Position position;
  LinkedList<unsigned char> sub_contour;
};

//----------------------------------------------Global variables ----------------------------------------------
LinkedList<Linked_position> contour;
unsigned char hysteresis[320][240];
//image axis are top to bottom and left to right
Directions priority_matrix[8] = {{-1,1},{-1,0},{1,-1},{-1,-1},{1,-1},{1,0},{1,1},{0,1}};// = {{5,6,7},{4,-1,8},{3,2,1}};

void fill_matrix(unsigned char hysteresis[320][240]){
  for ( int i =0; i < 320; i++){
    for ( int j =0; j < 240; j++){
      hysteresis[i][j] = 0;
  
    }
  }
}

void find_contours(unsigned char hysteresis[320][240], LinkedList<Linked_position>& contour ){
  int x_cont, y_cont = 0;
  int last_contour_index =0;
  bool contour_found = false;
  for ( int i = 0; i < 320; i++){
    for ( int j = 0; j < 240; j++){
      // if a valid point is found try to to connect it with neighbours
      if (hysteresis[i][j] == 0x01){
        //0x03 = used contour
        hysteresis[i][j] = 0x03;
        contour_found = true;
        Linked_position new_initial_contour;
        y_cont = i;
        x_cont = j;
        new_initial_contour.position.x = j;
        new_initial_contour.position.y = i;
        new_initial_contour.sub_contour.add(0);
        contour.add(new_initial_contour);
        last_contour_index = contour.size() -1;
        while(contour_found = true){
          //checking valid neighbours using priority matrix
          for (int k =0 ; k< 8; k++){
            if (y_cont+priority_matrix[k].y >0 && x_cont+priority_matrix[k].x >0 ){
              if (hysteresis[y_cont+priority_matrix[k].y][x_cont+priority_matrix[k].x] == 0x01){
                hysteresis[y_cont+priority_matrix[k].y][x_cont+priority_matrix[k].x] = 0x03;
                contour.get(last_contour_index).sub_contour.add(k);
                x_cont = x_cont+priority_matrix[k].x;
                y_cont = y_cont+priority_matrix[k].y;
                break;
              }
            }
          }
          Linked_position last_contour;
          last_contour.position.x = j;
          last_contour.position.y = i;
          contour.add
          contour_found = false;
        }
        

      }
      
  
    }
  }
}
void setup() {
  // put your setup code here, to run once:
}

void loop() {
  fill_matrix(hysteresis);

  find_contours(hysteresis,contour);
  
  Linked_position sub_data;
  sub_data.position.x = 20;
  sub_data.position.y = 20;
  sub_data.sub_contour.add(5);
  sub_data.sub_contour.add(5);
  sub_data.sub_contour.add(7);
  contour.add(sub_data);
}
