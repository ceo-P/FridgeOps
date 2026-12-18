#pragma once

const char WEB_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="ja">
  <head>
    <meta charset="UTF-8">
    <title>CryoNode</title>
  </head>
  <body>
    <h1>CryNode</h1>
    <p id="status">Loading...</p>

    <script>
      const states = ["CLOSED","OPEN","WARNING","ALERT"];

      async function UpdateStatus() {
        try {
          const res = await fetch("/api/status");
          const data = await res.json();

          console.log(data.status);
        
          document.getElementById("status").textContent = states[data.status];
        } catch (error) {
            console.error(error);
        }
      }

      UpdateStatus();
      setInterval(UpdateStatus,1000);
    </script>
  </body>
</html>
)rawliteral";