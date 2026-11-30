
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1766.95 | 0.108023 | 990.293ms | 18245 | 640 | 72418.6 | 9847.34 | 0.0650133 | 1.71629 | 1(Win) | true |
| Jsonifier | 1550.97 | 0.076202 | 1124.61ms | 18245 | 4890 | 357374 | 11218.7 | 0.0280398 | 1.95428 | 2(Loss) | true |
| simdjson (ondemand) | 1176.01 | 0.0925044 | 1489.16ms | 18245 | 640 | 119887 | 14795.6 | 0.0126743 | 2.58046 | 3(Loss) | true |
| Glaze | 971.854 | 0.0518029 | 1793.7ms | 18245 | 2560 | 220209 | 17903.7 | 0.07783 | 3.1232 | 4(Loss) | true |
