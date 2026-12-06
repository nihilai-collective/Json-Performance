
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2717.34 | 0.136726 | 636.894ms | 18245 | 2560 | 196221 | 6403.25 | 0.11833 | 0.906756 | 1(Win) | true |
| Jsonifier | 2469.94 | 0.10818 | 710.784ms | 18245 | 4890 | 283999 | 7044.62 | 0.0561088 | 0.998348 | 2(Loss) | true |
| simdjson (ondemand) | 1986.88 | 0.0665349 | 935.361ms | 18245 | 30 | 1018.51 | 8757.33 | 0.0346496 | 1.2424 | 3(Loss) | true |
| Glaze | 1887.53 | 0.212197 | 939.666ms | 18245 | 1280 | 489768 | 9218.31 | 0.134791 | 1.3079 | 4(Loss) | true |
