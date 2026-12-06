
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 920.266 | 0.254549 | 6806.96ms | 1834197 | 30 | 7.02311e+08 | 1.90078e+06 | 0.284157 | 2.69034 | 1(Win) | true |
| Jsonifier (two-stage) | 834.387 | 0.097018 | 7391.46ms | 1834197 | 40 | 1.65471e+08 | 2.09642e+06 | 0.0998269 | 2.96725 | 2(Loss) | true |
| Glaze | 749.128 | 0.138775 | 8204.19ms | 1834197 | 160 | 1.68004e+09 | 2.33502e+06 | 0.363839 | 3.30503 | 3(Loss) | true |
| simdjson (ondemand) | 669.99 | 0.155078 | 8939.66ms | 1834197 | 160 | 2.62288e+09 | 2.61083e+06 | 0.290618 | 3.69536 | 4(Loss) | true |
