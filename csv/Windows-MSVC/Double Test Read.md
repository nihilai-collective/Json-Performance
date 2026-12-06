
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 629.11 | 0.106521 | 276.16ms | 1811 | 320 | 2736.58 | 2745.31 | 0.3064 | 3.89439 | 1(Win) | true |
| Glaze | 392.691 | 0.0438036 | 452.871ms | 1811 | 320 | 1187.7 | 4398.12 | 0.170237 | 6.25835 | 2(Loss) | true |
| simdjson (ondemand) | 162.271 | 0.294311 | 709.251ms | 1811 | 30 | 29436.8 | 10643.3 | 0.471995 | 15.1951 | 3(Loss) | true |
