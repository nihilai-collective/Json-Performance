
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2030.81 | 0.107974 | 5757.32ms | 7351818 | 30 | 4.16878e+08 | 3.45244e+06 | 1.19904 | 1(Win) | true |
| simdjson (reflection) | 1971.63 | 0.277949 | 5873.93ms | 7351818 | 80 | 7.81552e+09 | 3.55606e+06 | 0.476492 | 2(Loss) | true |
| Jsonifier | 1934.62 | 0.550674 | 5935.21ms | 7351818 | 30 | 1.19484e+10 | 3.62409e+06 | 0.0926221 | 3(Loss) | true |
| simdjson (ondemand) | 1616.74 | 0.268443 | 6917.63ms | 7351818 | 30 | 4.06567e+09 | 4.33665e+06 | 1.04812 | 4(Loss) | true |
| Glaze | 1579.78 | 0.580427 | 7189.83ms | 7351818 | 30 | 1.99073e+10 | 4.43811e+06 | 0.732731 | 5(Loss) | true |
