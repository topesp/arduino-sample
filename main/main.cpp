#include <Arduino.h>

#include "Shell.h"

#define TAG "arduino_main"

int shell_reader(char * data);
void shell_writer(char data);

int command_mycommand(int argc, char** argv);
int command_othercommand(int argc, char** argv);

extern "C" void app_main(void)
{
    Serial.begin(115200);
    delay(1000);

    shell_init(shell_reader, shell_writer, 0);

    // Add commands to the shell
    shell_register(command_mycommand, PSTR("mycommand"));
    shell_register(command_othercommand, PSTR("othercommand")); 

    while (1)
    {
        shell_task();
        delay(100);
    }
}

int command_mycommand(int argc, char** argv)
{
  shell_println("Running \"mycommand\" now");
  shell_println("Exit...");
  return SHELL_RET_SUCCESS;
}

int command_othercommand(int argc, char** argv)
{
  shell_println("Running \"othercommand\" now");
  shell_println("Exit...");
  esp_restart();
  return SHELL_RET_SUCCESS;
}

/**
 * Function to read data from serial port
 * Functions to read from physical media should use this prototype:
 * int my_reader_function(char * data)
 */
int shell_reader(char * data)
{
  // Wrapper for Serial.read() method
  if (Serial.available()) {
    *data = Serial.read();
    return 1;
  }
  return 0;
}

/**
 * Function to write data to serial port
 * Functions to write to physical media should use this prototype:
 * void my_writer_function(char data)
 */
void shell_writer(char data)
{
  // Wrapper for Serial.write() method
  Serial.write(data);
}