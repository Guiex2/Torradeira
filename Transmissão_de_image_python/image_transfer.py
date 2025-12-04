import serial
import serial.tools.list_ports
import matplotlib.pyplot as plt
import time
from PIL import Image

def find_arduino_port():
    arduino_ports = [
        p.device
        for p in serial.tools.list_ports.comports()
        if "SERIAL" in p.description  # Adjust this condition based on your Arduino's description
    ]
    for p in serial.tools.list_ports.comports():
        print(p.description)
    if not arduino_ports:
        raise ValueError("No Arduino/esp found!")
    
    if len(arduino_ports) > 1:
        print("Multiple Arduinos/esp found. Using the first one.")
    
    return arduino_ports[0]
try:
    arduino_port = find_arduino_port()
    print(f"Arduino/esp found on port: {arduino_port}")

    # Now you can use PySerial to communicate with your Arduino on this port.
    # For example:
    ser = serial.Serial(arduino_port, baudrate=115200)
    #ser.write(b"Hello Arduino!")

except ValueError as e:
    print(e)
    
image = Image.open('C:/Users/ebfmi/Desktop/trabalhos/Poli/5/lab dig/toaster/image_examples/balb_canny_240.jpg')
grayscale_image = image.convert('L')
for y in range(120):
    print("sending line ",y)
    for x in range(160):
        pixel = grayscale_image.getpixel((x,y))
        #print(".")
        try:
            if pixel > 10:
                #print("sending one in ---------------------", x," x ", y, " y ")
                ser.write(b'1')
            else:
                #print("sending zero in ", x," x ", y, " y ")
                ser.write(b'0')
            while True:
                response = ser.readline().decode('utf-8').strip()
                if response =="k":
                    break
                else:
                    print(response)
            #time.sleep(0.001)
        except Exception as e:
            print(f"An error occurred: {e}")
# Display the image using matplotlib
#ser.write(b'2')
while True:
    try:
        response = ser.readline().decode('utf-8').strip()
       
        print(response)
    except Exception as e:
        print(f"An error occurred: {e}")