#ifndef WEBPAGE_H
#define WEBPAGE_H

const char* webpage = R"=====(

<!DOCTYPE html>
<html>
    <head>
        <link rel="stylesheet" type="text/css" href="main_style.css">
        <title>ESP8266</title>
        <style>
            body{
                background-color: #5F9EA0;
                color: white;
            }
        </style>

    </head>
    <body>
        <h1>ESP8266 Web Server</h1>
        <p>This is a simple web server running on ESP8266.</p>

        <div>
            <Button><a href="deviceCheck.html">connection check</a></Button>
            <Button><a href="observe.html">observe</a></Button>
            <Button><a href="storage.html">storage</a></Button>
        </div>

    </body>
</html>


)=====";

const char* observe = R"=====(

<!DOCTYPE html>
<html>
    <head>
        <script src="https://cdn.jsdelivr.net/npm/chart.js@4.5.0"></script>
        <title>Observe</title>
        <style>
            body{
                background-color: #5F9EA0;
                color: white;
            }
        </style>
    </head>
    <body>
        <h1>Observe Window</h1>
        <p>Brightness: <span style="color:red"><span id="lightness">Loading...</span></span></p>
        <p>Temperature: <span style="color:red"><span id="temperature">Loading...</span></span></p>
        <p>Humidity: <span style="color:red"><span id="humidity">Loading...</span></span></p>
        <p>Moisture: <span style="color:red"><span id="moisture">Loading...</span></span></p>

        <canvas id="dataChart" style="width:100%,height:100%"></canvas>
        <script>
            const SENSOR_MAX = 5;
            function fetchSensor(){
                
                fetch("/allSensorRequest")
                .then(response => response.text())
                .then(data=>{
                    document.getElementById("lightness").textContent = data.split(",")[1];
                    window.addLightReading(data.split(",")[1]);
                    document.getElementById("temperature").textContent = data.split(",")[2]
                    window.addTempReading(data.split(",")[2]);
                    document.getElementById("humidity").textContent = data.split(",")[3];
                    window.addHumiReading(data.split(",")[3]);
                    document.getElementById("moisture").textContent = data.split(",")[4];
                    window.addMoisReading(data.split(",")[4]);
                })
                .catch(err=>{
                    console.error("fetchSensor error",err);
                });
            }
            setInterval(fetchSensor,5000);
                        
            /*
            function fetchLightness(){
                fetch("/lightness")
                .then(response => response.text())
                .then(data => {
                    // parse numeric reading from the device
                    const num = parseFloat(data);
                    if (Number.isNaN(num)) {
                        // show raw text if parsing failed
                        document.getElementById("lightness").textContent = data;
                        return;
                    }
                    // Invert the reading so larger values mean brighter light
                    // (e.g. if sensor returns low=bright, high=dark)
                    let inverted = SENSOR_MAX - num;
                    // clamp to valid range
                    if (inverted < 0) inverted = 0;
                    if (inverted > SENSOR_MAX) inverted = SENSOR_MAX;
                    document.getElementById("lightness").textContent = inverted.toFixed(2);
                    // If a chart updater is available, pass the inverted numeric value to it
                    if (typeof window.addLightReading === 'function') {
                        window.addLightReading(inverted);
                    }
                })
                .catch(err => {
                    console.error('fetchLightness error', err);
                });
            }
            
            function fetchTemp(){
                fetch("/temp")
                .then(tempresponse => tempresponse.text())
                .then(tempdata => {
                    const num=parseFloat(tempdata);
                    if (Number.isNaN(num)) {
                        document.getElementById("temperature").textContent = num;
                        return;
                    }
                    document.getElementById("temperature").textContent = num.toFixed(2);
                    if (typeof window.addTempReading === 'function') {
                        window.addTempReading(num);
                    }
                });
            }
            
            function fetchHumi(){
                fetch("/humi")
                .then(humiresponse => humiresponse.text())
                .then(humidata => {
                    const num=parseFloat(humidata);
                    if (Number.isNaN(num)) {
                        document.getElementById("humidity").textContent = num;
                        return;
                    }
                    document.getElementById("humidity").textContent = num.toFixed(2);
                    if (typeof window.addHumiReading === 'function') {
                        window.addHumiReading(num);
                    }
                });
            }
            
            function fetchMois(){
                fetch("/mois")
                .then(moisresponse => moisresponse.text())
                .then(moisdata => {
                    const num=parseFloat(moisdata);
                    if (Number.isNaN(num)) {
                        document.getElementById("moisture").textContent = num;
                        return;
                    }
                    document.getElementById("moisture").textContent = num.toFixed(2);
                    if (typeof window.addMoisReading === 'function') {
                        window.addMoisReading(num);
                    }
                });
            }
            function fetchAllSensor(){
                fetchLightness();
                fetchTemp();
                fetchHumi();
                fetchMois();
            }
            
            
            setInterval(fetchAllSensor,1000);
            */
            
        </script>
        <script>
            (function(){//bracket infront of function call immediately when it create, no function name require ^^
                const maxPoints = 9;
                const labels = ["-300","-270","-240","-210","-180","-150","-120","-90","-60","-30","+0"];
                // Keep labels fixed (x-axis). Start dataValues with placeholders so dataset aligns with labels.
                //const dataValues = Array(labels.length).fill(null);//create a array with labels.length slot and fill with null, so the y value should present null until data come in.

                const lightnessValue=Array(labels.length).fill(null);
                const tempValue=Array(labels.length).fill(null);
                const humiValue=Array(labels.length).fill(null);
                const moisValue=Array(labels.length).fill(null);

                const canvas = document.getElementById('dataChart');
                const ctx = canvas.getContext('2d');

                const dataChart = new Chart(ctx, {
                type: 'line',
                data: {
                    labels: labels,
                    datasets: [{
                        label: 'Brightness',
                        data: lightnessValue,
                        fill: false,
                        tension: 0,
                        backgroundColor: 'rgba(255,255,255,1)',
                        borderColor: 'rgba(255,255,255,1)',
                        borderWidth: 2,
                        pointRadius: 2,
                    },
                    {
                        label:'Temperature',
                        data:tempValue,
                        fill:false,
                        tension:0,
                        backgroundColor:'rgba(84,255,159,1)',
                        borderColor:'rgba(84,255,159,1)',
                        borderWidth:2,
                        pointRadius:2,
                    },
                    {
                        label:'Humidity',
                        data:humiValue,
                        fill:false,
                        tension:0,
                        backgroundColor:'rgba(0,0,255,1)',
                        borderColor:'rgba(0,0,255,1)',
                        borderWidth:2,
                        pointRadius:2,

                    },{
                        label:'Moisture',
                        data:moisValue,
                        fill:false,
                        tension:0,
                        backgroundColor:'rgba(0, 0, 0, 1)',
                        borderColor:'rgba(0,0,0,1)',
                        borderWidth:2,
                        pointRadius:2,
                    }]
                },
                options: {
                    animation: false,
                    plugins: {
                        legend: { 
                            display: true,
                            labels:{
                                color: 'white',//label color set to white
                            }
                        },
                        title: {
                            display: true,
                            text: 'Lightness Data Over Time',
                            color: 'white',
                            
                            font: { size: 16 }
                        }
                    },
                    scales: {
                        x: { 
                            display: true,
                            ticks: { 
                                color: 'white' 
                            },//x axis label color set to white
                        },
                        y: { 
                            beginAtZero: true,
                            ticks: { 
                                color: 'white' 
                            },//y axis label color set to white
                        },
                    }
                }
                });


                function addLightReading(value) {
                    // Keep the x-axis labels fixed. Shift only the data array so new value
                    // appears at the rightmost position (index labels.length-1).
                    lightnessValue.push(value);
                    if (lightnessValue.length > maxPoints) {//check the length of lightnessValue
                        lightnessValue.shift();//remove old data when new data come in
                    }
                    dataChart.update();//re-render the chart using current labels and lightnessValue.
                }
                window.addLightReading = function(v) { addLightReading(v); };//global property

                function addTempReading(value) {
                    // Keep the x-axis labels fixed. Shift only the data array so new value
                    // appears at the rightmost position (index labels.length-1).
                    tempValue.push(value);
                    if (tempValue.length > maxPoints) {//check the length of tempValue
                        tempValue.shift();//remove old data when new data come in
                    }
                    dataChart.update();//re-render the chart using current labels and tempValue.
                }
                window.addTempReading = function(v) { addTempReading(v); };//global property

                function addHumiReading(value) {
                    humiValue.push(value);
                    if (humiValue.length > maxPoints) {
                        humiValue.shift();
                    }
                    dataChart.update();
                }
                window.addHumiReading = function(v) { addHumiReading(v); };

                function addMoisReading(value){
                    moisValue.push(value);
                    if(moisValue.length > maxPoints){
                        moisValue.shift();
                    }
                    dataChart.update();
                }
                window.addMoisReading=function(v){addMoisReading(v);}
                
            })();
        </script>


    </body>
</html>
)=====";

const char* storage = R"=====(


<!DOCTYPE html>
<html>
    <head>
        <link rel="stylesheet" type="text/css" href="main_style.css">
        <title>Storage</title>
        <style>
            body{
                background-color: #5F9EA0;
                color: white;
                white-space: pre-line; /* Preserve whitespace and line breaks in the displayed text */
            }
        </style>
    </head>
    <body>
        <h1>Storage</h1>
        <p><span style="color:red"><span id="fileData">Loading...</span></span></p>
        <button onclick="readStoradeData()">Click</button>
        <script>
            function readStoradeData(){
                fetch("/readStoredData")
                .then(response => response.text())
                .then(data=>{
                    document.getElementById("fileData").textContent = data;
                })
                .catch(err=>{
                    console.error("fetch stored data error",err);
                });
            }
            
        </script>
    </body>
</html>



)=====";

const char* deviceCheck = R"=====(

<!DOCTYPE html>
<html>
    <head>
        <script src="https://cdn.jsdelivr.net/npm/chart.js@4.5.0"></script>
        <title>Observe</title>
        <style>
            body{
                background-color: #5F9EA0;
                color: white;
            }
        </style>
    </head>
    <body>
        <h1>Device Connection Check</h1>
        <p>Brightness Sensor Connection:<span id="lightness", style="color: red;"> No Connection</span></p>
        <p>Temperature Sensor Connection:<span id="temperature", style="color: red;"> No Connection</span></p>
        <p>Humidity Sensor Connnection:<span id="humidity", style="color: red;"> No Connection</span></p>
        <p>moisture Sensor Connnection:<span id="moisture", style="color: red;"> No Connection</span></p>
        <button onclick="checkConnection()">TEST</button>
    </body>
    <script>
        function checkConnection(){
            fetch("/allSensorRequest")
            .then(response => response.text())
            .then(data=>{
                document.getElementById("lightness").textContent = data.split(",")[1];
                document.getElementById("temperature").textContent = data.split(",")[2]
                document.getElementById("humidity").textContent = data.split(",")[3];
                document.getElementById("moisture").textContent = data.split(",")[4];
            });
        }
    </script>
</html>
)=====";

#endif