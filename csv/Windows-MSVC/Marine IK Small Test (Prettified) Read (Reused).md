
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1634.17 | 0.130188 | 1264.06ms | 18245 | 40 | 7685.9 | 10647.5 | 0.196048 | 1.5119 | 1(Win) | true |
| Jsonifier | 1406.01 | 0.207952 | 1403.72ms | 18245 | 2560 | 1.69542e+06 | 12375.3 | 0.332533 | 1.75656 | 2(Loss) | true |
| simdjson (ondemand) | 697.191 | 0.10368 | 2642.2ms | 18245 | 4890 | 3.27404e+06 | 24957 | 0.502543 | 3.54644 | 3(Loss) | true |
| Glaze | 553.695 | 0.160547 | 3420.97ms | 18245 | 1280 | 3.25807e+06 | 31424.8 | 0.0665829 | 4.46764 | 4(Loss) | true |
