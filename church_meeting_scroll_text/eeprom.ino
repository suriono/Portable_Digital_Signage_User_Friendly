// =================== EEPROM: write ====================

void EEPROM_write(int count, String new_msg) {
  Message Msg_struct;

  int addr = MSG_STRUCT_SIZE * (count % (EEPROM.length()/MSG_STRUCT_SIZE));

  Serial.print("   ... write to addr: "); Serial.print(addr); 
  Serial.print(", msg size: "); Serial.print(sizeof(new_msg));
  Serial.print(", msg: "); Serial.println(new_msg);
  
  // Update struct
  new_msg.toCharArray(Msg_struct.msg, MSG_SIZE);
  Msg_struct.msg[new_msg.length()] = '\0'; // Ensure null-termination
  Msg_struct.count = count;
  EEPROM.put(addr, Msg_struct);
  if (EEPROM.commit()) {
    Serial.println("EEPROM successfully committed.");
  } else {
    Serial.println("ERROR! EEPROM commit failed");
  }
  Serial.println(" --- Read the EEPROM:");
  EEPROM_Last_Message();
  Serial.println("==========End of EEPROM write ============");
}

// ================= EEPROM: Read and return the last struct data ====================

Message EEPROM_Last_Message() {
  Message new_struct, last_struct;
  int addr;
  uint16_t  last_count = 0;

  for (addr = 0; addr<EEPROM_SIZE; addr+=MSG_STRUCT_SIZE) {
    byte ch = EEPROM.read(addr);
    if (ch == 255) { // 0xFF indicates an unwritten cell
      if (addr == 0) {        // never been written
        strcpy(new_struct.msg, DEFAULT_MSG);
        new_struct.count = 0;
        // For the first, use the default and write to EEPROM
        EEPROM_write(0, DEFAULT_MSG);
        return new_struct;
      }
      Serial.println("... reached the end of EEPROM");
      return last_struct;

    } else {         // not empty
      EEPROM.get(addr, new_struct);
      Serial.print("Read addr:"); Serial.print(addr);
      Serial.print(", count: "); Serial.print(new_struct.count);
      Serial.print(", last count: "); Serial.print(last_count);
      Serial.print(",msg:");Serial.println(new_struct.msg);

      if ( (new_struct.count > last_count) || (addr == 0) ) {
        last_count = new_struct.count;
        last_struct = new_struct;
      }
      //Serial.println();
    }
  }
  Serial.println(" ...... reached the bottom of EEPROM_Last_Message()");
  return last_struct;
}
