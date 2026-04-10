/*
**********************************************************************************************************************
  
                                    Addicore Illuminated Arcade Button Example Sketch
                                                        by Addicore.com
    
**********************************************************************************************************************
  Example sketch for the Addicore Illuminated Arcade Push Button found
  at https://www.addicore.com/products/led-illuminated-arcade-push-button
  
  The LED in the button will grow brighter then grow dimmer and repeat that pattern until the arcade button is pressed.
  When pressed then the LED will be max brightness until the button is released.
  
  Wiring:
             Arcade Button ---> Arduino
                 +LED             5
                 -LED             GND
                 Sw_1             GND
                 Sw_2             6
                 
**********************************************************************************************************************
 Revision History:

       12-15-2024   Craig Thompson                  Originally Authored
        4-10-2026   Andre A. McKay    Version 1.0   Initial Release
       

 Copyright (C) 2026  Boffintronics, LLC

 This program is free software; you can redistribute it and/or
 modify it under the terms of the GNU General Public License
 as published by the Free Software Foundation; either version 3
 of the License, or (at your option) any later version.

 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with this program; if not, write to the Free Software
 Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.

**********************************************************************************************************************  
*/

//Arduino pins attached to the arcade button 
#define arcade_button_LED    5
#define arcade_button        6

byte LED_value = 0;
bool LED_increasing = true;
bool button_press = false;

// the setup routine runs once when you press reset:
void setup() {
  Serial.begin(9600);                          // initialize serial communication at 9600 bits per second:
  pinMode(arcade_button, INPUT_PULLUP);        // Enable the pullup resistor on pin 6 for the input from the button's switch
  pinMode(arcade_button_LED, OUTPUT);          // Set the pin attached to the arcade button's LED to be an output pin
}

// the loop routine runs over and over again forever:
void loop() {
  button_press = digitalRead(arcade_button);   // read the x axis value
  button_press = !button_press;                // invert the input from the button's switch
  
  if( !button_press )                          // Check if the button was not pressed
  {
    analogWrite(arcade_button_LED, LED_value); // Update the LED brightness to the new value
  } else {
    analogWrite(arcade_button_LED, 255);       // Update the LED brightness to the Maximum value to indicate the button is pressed
  }
  
  if(LED_value < 255 && LED_increasing)        // Check if the LED brightness is increasing and if it is still below the max brightness
  {
    LED_value = LED_value + 5;                 // Increase the LED brightness
  } else {
    LED_increasing = false;                    // When the maximum brightness is reached start decreasing the brightness
  }
  if(LED_value > 0 && !LED_increasing)         // Check if the LED brightness is decreasing and if it is still above the minimum brightness
  {
    LED_value = LED_value - 5;                 // Decrease the LED brightness
  } else {
    LED_increasing = true;                     // When the minimum brightness is reached start increasing the brightness
  }
  
  // print over serial the button state:
  Serial.print("Button: ");
  Serial.println(button_press);
  delay(10);        // delay in between reads
}