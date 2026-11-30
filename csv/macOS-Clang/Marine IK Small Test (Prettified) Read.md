
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2021.62 | 0.396426 | 867.695ms | 18245 | 30 | 34924.9 | 8606.87 | 0.0344567 | 1(Win) | true |
| Jsonifier | 1860.83 | 0.167098 | 907.9ms | 18245 | 4890 | 1.19378e+06 | 9350.53 | 0.175541 | 2(Loss) | true |
| simdjson (ondemand) | 1213.32 | 0.0624526 | 1551.69ms | 18245 | 40 | 3208.45 | 14340.6 | 0.0702463 | 3(Loss) | true |
| Glaze | 1168.97 | 0.0946924 | 1498.05ms | 18245 | 30 | 5959.8 | 14884.7 | 0.0282089 | 4(Loss) | true |
