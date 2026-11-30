
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 698.014 | 0.358405 | 7761.93ms | 1834197 | 160 | 1.29072e+10 | 2.506e+06 | 0.0445481 | 4.354 | 1(Win) | true |
| Jsonifier (two-stage) | 605.016 | 0.231871 | 8974.49ms | 1834197 | 160 | 7.19071e+09 | 2.89121e+06 | 0.155171 | 5.02327 | 2(Loss) | true |
| Glaze | 317.288 | 0.248068 | 8340.97ms | 1834197 | 80 | 1.49629e+10 | 5.51306e+06 | 0.269201 | 9.5792 | 3(Loss) | true |
| simdjson (ondemand) | 204.378 | 0.364072 | 5992.67ms | 1834197 | 30 | 2.91286e+10 | 8.5588e+06 | 0.167281 | 14.8716 | 4(Loss) | true |
