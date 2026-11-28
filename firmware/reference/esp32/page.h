#pragma once

String webpage() {
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<title>AquaSense Telemetry</title>
<meta http-equiv="refresh" content="2">
<style>
body{
    font-family: Arial;
    background: linear-gradient(135deg,#0f2027,#203a43,#2c5364);
    text-align:center;
    color:white;
}
.container{
    display:flex;
    flex-wrap:wrap;
    justify-content:center;
    gap:20px;
    padding:20px;
}
.card{
    background:white;
    color:black;
    width:250px;
    padding:20px;
    border-radius:15px;
    box-shadow:0px 4px 15px rgba(0,0,0,0.3);
}
.card h2{
    color:#007BFF;
}
</style>
</head>
<body>

<h1>AquaSense Telemetry</h1>

<p>Historical interface · simulated routing decisions</p>
<div class="container">
)rawliteral";

  page += "<div class='card'><h2>Distance</h2><p>"+distanceVal+" cm</p></div>";
  page += "<div class='card'><h2>IR Edges</h2><p>"+dropVal+"</p></div>";
  page += "<div class='card'><h2>Soil ADC</h2><p>"+moistureVal+"</p></div>";
  page += "<div class='card'><h2>Temperature</h2><p>"+tempVal+" °C</p></div>";
  page += "<div class='card'><h2>Humidity</h2><p>"+humidityVal+" %</p></div>";
  page += "<div class='card'><h2>LCD</h2><p>"+lcdLine1+"<br>"+lcdLine2+"</p></div>";
  page += "<div class='card'><h2>Status</h2><p>"+latestStatus+"</p></div>";
  page += "<div class='card'><h2>Time</h2><p>"+timeString+"</p></div>";
  page += "<div class='card'><h2>Anomaly</h2><p>"+anomalyStatus+"</p></div>";

  page += "</div></body></html>";

  return page;
}

