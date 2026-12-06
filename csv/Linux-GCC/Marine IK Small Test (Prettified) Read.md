
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2713.73 | 0.140073 | 646.502ms | 18245 | 2560 | 206491 | 6411.75 | 0.0269878 | 0.9085 | 1(Win) | true |
| Jsonifier | 2497.58 | 0.132503 | 702.263ms | 18245 | 2560 | 218142 | 6966.67 | 0.14603 | 0.987471 | 2(Loss) | true |
| simdjson (reflection) | 2317.92 | 0.194213 | 755.423ms | 18245 | 1280 | 272055 | 7506.62 | 0.0648277 | 1.06423 | 3(Loss) | true |
| simdjson (ondemand) | 1808.93 | 0.101251 | 966.106ms | 18245 | 4890 | 463817 | 9618.81 | 0.294193 | 1.36475 | 4(Loss) | true |
| Glaze | 1800.13 | 0.172302 | 966.753ms | 18245 | 1280 | 355034 | 9665.83 | 0.0746759 | 1.37151 | 5(Loss) | true |
