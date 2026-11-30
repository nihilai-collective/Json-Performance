
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1046.39 | 0.0760781 | 1251.79ms | 4630 | 4890 | 50397.2 | 4219.77 | 0.156096 | 4.82977 | 23.014 | 4.63348 | 0.00469478 | 4.77017e-05 | 1.09537e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 943.188 | 0.105778 | 1302.1ms | 4630 | 2560 | 62775.8 | 4681.47 | 0.0526483 | 5.39089 | 25.8164 | 5.0959 | 0.00559901 | 4.89336e-05 | 1.15585e-05 | 2(Loss) | true |
| Glaze | 877.524 | 0.122927 | 1339.16ms | 4630 | 1280 | 48972.2 | 5031.78 | 0.0154928 | 5.80148 | 26.8613 | 5.03845 | 0.00287038 | 5.5683e-05 | 1.48488e-05 | 3(Loss) | true |
| simdjson (ondemand) | 864.805 | 0.111433 | 1351.96ms | 4630 | 2560 | 82869.8 | 5105.79 | 0.330232 | 5.85018 | 27.94 | 4.68683 | 0.00218472 | 9.56736e-05 | 4.21841e-05 | 4(Loss) | true |
