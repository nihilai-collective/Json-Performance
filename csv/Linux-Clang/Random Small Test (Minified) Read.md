
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2012.81 | 0.0672507 | 243.273ms | 5094 | 40 | 105.382 | 2413.55 | 0.0545234 | 1.21663 | 1(Win) | true |
| Jsonifier (two-stage) | 1756.73 | 0.131927 | 267.008ms | 5094 | 80 | 1064.79 | 2765.38 | 0.018084 | 1.39512 | 2(Loss) | true |
| Glaze | 1244.93 | 0.54917 | 390.317ms | 5094 | 320 | 146958 | 3902.24 | 0.191031 | 1.97526 | 3(Loss) | true |
| simdjson (ondemand) | 845.119 | 0.110571 | 567.65ms | 5094 | 4890 | 197548 | 5748.33 | 0.168443 | 2.91478 | 4(Loss) | true |
