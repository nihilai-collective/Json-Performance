
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1841.64 | 0.106837 | 168.66ms | 3223 | 40 | 127.179 | 1669 | 0.186086 | 1.32235 | 1(Win) | true |
| Jsonifier (two-stage) | 1578.47 | 0.0753207 | 200.158ms | 3223 | 80 | 172.095 | 1947.26 | 0.214584 | 1.54614 | 2(Loss) | true |
| Glaze | 1329.74 | 0.107055 | 234.971ms | 3223 | 30 | 183.707 | 2311.5 | 0.0158652 | 1.8403 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1304.63 | 0.309929 | 239.136ms | 3223 | 1280 | 68246.8 | 2355.99 | 0.212343 | 1.87523 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1300.07 | 0.155767 | 243.187ms | 3223 | 40 | 542.5 | 2364.25 | 0.0711488 | 1.88121 | 4(Tie) | true |
