void handleRequest() {
  WiFiClient client = wifiServer.available();
  if (!client) return;

  Serial.println("Client connected.");
  unsigned long timeout = millis();
  String request = "";

  // Wait up to 1 second for data from client
  while (client.connected() && millis() - timeout < 1000) {
    if (client.available()) {
      char c = client.read();
      request += c;
      if (c == '\n' && request.endsWith("\r\n\r\n")) {
        break;  // End of headers
      }
    }
  }

  request.trim();

  if (request.indexOf("GET /file") >= 0) {
    const char* boundary = "MyBoundary123";
    const char* files[] = {"/FR.csv", "/DevInf.csv"};
    const int fileCount = 2;

    client.println("HTTP/1.1 200 OK");
    client.print("Content-Type: multipart/mixed; boundary=");
    client.println(boundary);
    client.println("Connection: close");
    client.println();

    for (int i = 0; i < fileCount; i++) {
      File file = SD.open(files[i], FILE_READ);
      if (file) {
        client.print("--");
        client.println(boundary);
        client.println("Content-Type: text/csv");

        String filename = String(files[i]);
        int lastSlash = filename.lastIndexOf('/');
        if (lastSlash >= 0) filename = filename.substring(lastSlash + 1);

        client.print("Content-Disposition: attachment; filename=\"");
        client.print(filename);
        client.println("\"");
        client.println();

        while (file.available()) {
          client.write(file.read());
        }
        client.println();  // Separate parts
        file.close();
      }
    }

    client.print("--");
    client.print(boundary);
    client.println("--");
  } else {
    client.println("HTTP/1.1 404 Not Found");
    client.println("Content-Type: text/plain");
    client.println("Connection: close");
    client.println();
    client.println("404 - Not Found");
  }

  delay(1);            // Ensure data is sent
  client.flush();      // Clear buffer
  client.stop();       // Close connection
  Serial.println("Client disconnected.");
}

