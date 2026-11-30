
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2937.35 | 0.0991928 | 686.703ms | 18245 | 30 | 1035.76 | 5923.63 | 0.264339 | 0.838875 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2929.44 | 0.155589 | 683.824ms | 18245 | 2560 | 218635 | 5939.63 | 0.0613841 | 0.841026 | 1(Tie) | true |
| simdjson (reflection) | 2389.09 | 0.402353 | 817.31ms | 18245 | 320 | 274781 | 7283.01 | 0.141023 | 1.03237 | 3(Loss) | true |
| Glaze | 1975.37 | 0.0503049 | 976.008ms | 18245 | 40 | 785.362 | 8808.35 | 0.34751 | 1.2493 | 4(Loss) | true |
| simdjson (ondemand) | 1912.51 | 0.197824 | 1013.15ms | 18245 | 640 | 207309 | 9097.89 | 0.0148065 | 1.29061 | 5(Loss) | true |
