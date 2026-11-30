
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 682.135 | 0.349868 | 629.629ms | 4604 | 160 | 81144.7 | 6436.73 | 0.230558 | 1(Win) | true |
| Jsonifier (two-stage) | 577.635 | 0.090186 | 828.837ms | 4604 | 30 | 1409.82 | 7601.2 | 2.73991 | 2(Loss) | true |
| Glaze | 390.088 | 0.0783135 | 1196.67ms | 4604 | 4890 | 379952 | 11255.7 | 0.00953583 | 3(Loss) | true |
| simdjson (ondemand) | 298.031 | 0.186057 | 1463.57ms | 4604 | 4890 | 3.6741e+06 | 14732.4 | 1.08188 | 4(Loss) | true |
