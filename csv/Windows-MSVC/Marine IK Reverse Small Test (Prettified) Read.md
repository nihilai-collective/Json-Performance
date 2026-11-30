
----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1428.16 | 0.142347 | 1249.99ms | 18245 | 30 | 9022.99 | 12183.3 | 0.246846 | 1.72939 | 1(Win) | true |
| Jsonifier | 1224.04 | 0.127321 | 1465.42ms | 18245 | 40 | 13102.6 | 14215 | 0.105411 | 2.01858 | 2(Loss) | true |
| Glaze | 533.449 | 0.528401 | 3327.66ms | 18245 | 80 | 2.3764e+06 | 32617.5 | 0.454265 | 4.63655 | 3(Loss) | true |
| simdjson (ondemand) | 338.353 | 0.620716 | 5174.85ms | 18245 | 80 | 8.15127e+06 | 51425 | 0.56221 | 7.31272 | 4(Loss) | true |
