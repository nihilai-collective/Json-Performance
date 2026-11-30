
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1651.18 | 1.97146 | 135.421ms | 2158 | 320 | 193216 | 1246.4 | 0.764331 | 1(Tie) | true |
| Glaze STATISTICAL TIE | 1544.14 | 2.87559 | 148.022ms | 2158 | 160 | 235020 | 1332.8 | 0.603865 | 1(Tie) | true |
| Jsonifier (two-stage) | 1316.63 | 0.692618 | 154.357ms | 2158 | 2560 | 300055 | 1563.1 | 1.61878 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | 1255.51 | 1.73716 | 163.892ms | 2158 | 320 | 259473 | 1639.2 | 5.05097 | -(Tie) | false |
| simdjson (reflection) STATISTICAL TIE | 1211.18 | 2.98737 | 171.567ms | 2158 | 80 | 206138 | 1699.2 | 1.33588 | 4(Tie) | true |
