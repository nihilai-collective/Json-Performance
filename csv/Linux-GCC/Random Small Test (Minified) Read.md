
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2130.34 | 0.114093 | 231.154ms | 5094 | 30 | 203.076 | 2280.4 | 0.105134 | 1.1489 | 1(Win) | true |
| Jsonifier (two-stage) | 1943.54 | 0.0896283 | 259.704ms | 5094 | 160 | 803.051 | 2499.57 | 0.0690594 | 1.26059 | 2(Loss) | true |
| simdjson (reflection) | 1411.52 | 0.475628 | 348.269ms | 5094 | 320 | 85748.9 | 3441.69 | 0.108568 | 1.74068 | 3(Loss) | true |
| simdjson (ondemand) | 1274.1 | 0.152918 | 386.966ms | 5094 | 4890 | 166239 | 3812.9 | 0.449145 | 1.92991 | 4(Loss) | true |
| Glaze | 1254.39 | 0.102386 | 391.682ms | 5094 | 30 | 471.683 | 3872.8 | 0.0844202 | 1.96127 | 5(Loss) | true |
