
----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12812.2 | 0.411104 | 191.363ms | 24893 | 2560 | 148541 | 1852.9 | 0.253015 | 1(Win) | true |
| Glaze | 3052.45 | 0.657411 | 695.006ms | 24579 | 640 | 1.63112e+06 | 7679.2 | 0.877736 | 2(Loss) | true |
| simdjson (reflection) | 253.909 | 0.426406 | 9165.35ms | 24893 | 1280 | 2.03449e+08 | 93497.4 | 2.38795 | 3(Loss) | true |
