// ===============================================
void Neopixel_Initial() {
  matrix.begin(); 
  matrix.setTextWrap(true); 
  matrix.setBrightness(10);  // from 0 to 255
  matrix.setTextColor(matrix.Color(155, 0, 0));
  matrix.fillScreen(0);
  matrix.setCursor(0, 0);

  Send_Text("Welcome to River Hills", 50);
}

// ===================================================

void Neomatrix_scrolltext(String instr, byte R, byte G, byte B, byte end_empty_pixels) {

  matrix.setTextColor(matrix.Color(R,G,B));

  //Serial.println(instr.length());
  for (int x=0 ; x < (instr.length()*CHAR_WIDTH+end_empty_pixels); x++) {
    
    matrix.fillScreen(0);
    matrix.setCursor(-x+NCOLUMNS-1, 0);

    matrix.print(instr);
    matrix.show();
    delay(50);

    // Wifi and web server
    server.handleClient();  

  }
}

// ============== Send Text =================

void Send_Text(String inputstr, byte end_empty_pixels) {
 // ArduinoOTA.handle();
  int randn = random(0,767);
  byte red = 200;
  byte green = 200;
  byte blue = 0;

  if (randn < 256) {
      red = 255 - randn;
      green = randn;
  } else if (randn < 511) {
      green = 511 - randn;
      blue = randn - 256;
  } else {
      red = 767 - randn;
      blue = randn - 512;
  }
  
  Neomatrix_scrolltext(inputstr ,red, green, blue, end_empty_pixels);
}
