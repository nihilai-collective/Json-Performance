
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1565.17 | 0.744155 | 1152.42ms | 18245 | 160 | 1.095e+06 | 11116.9 | 0.378104 | 1.57652 | 1(Win) | true |
| Jsonifier | 1421.71 | 0.302036 | 1291.1ms | 18245 | 1280 | 1.749e+06 | 12238.6 | 1.01105 | 1.73709 | 2(Loss) | true |
| simdjson (ondemand) | 660.166 | 0.126927 | 2689.13ms | 18245 | 30 | 33574.7 | 26356.7 | 0.415617 | 3.74408 | 3(Loss) | true |
| Glaze | 520.786 | 0.170549 | 3383.11ms | 18245 | 1280 | 4.15602e+06 | 33410.6 | 0.0594288 | 4.74968 | 4(Loss) | true |
