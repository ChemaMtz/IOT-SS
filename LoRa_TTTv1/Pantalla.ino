// ---------------------------------------------------------------------------
// Muestra en la pantalla OLED los valores de sensores
// ---------------------------------------------------------------------------
void pantalla_Mostrar(){
  //Heltec.display->clear();
  Heltec.display->setTextAlignment(TEXT_ALIGN_LEFT);
  //Heltec.display->setFont(ArialMT_Plain_10);

  Heltec.display->drawString(1, 0, "Number of pack sent: " + String(id_msjLoRa-1));
  //Heltec.display->setFont(ArialMT_Plain_11);
  Heltec.display->drawString(7, 10, "* Hum: " + humedad + " %");
  Heltec.display->drawString(7, 20, "* Metano: " + Gas_C + " ppm");
  Heltec.display->drawString(7, 30, "* Temp: " + Tem_Cel + " °C");
  Heltec.display->drawString(7, 40, "* Batt: " + battNivel + " %");
}
