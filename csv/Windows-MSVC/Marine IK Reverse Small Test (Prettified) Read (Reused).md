
----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1973.85 | 0.0527632 | 1010.76ms | 18245 | 4890 | 105787 | 8815.17 | 0.140959 | 1.53602 | 1(Win) | true |
| Jsonifier | 1611 | 0.104962 | 1214.57ms | 18245 | 2560 | 329003 | 10800.6 | 0.0274944 | 1.88247 | 2(Loss) | true |
| Glaze | 1076.45 | 0.0889636 | 1739.79ms | 18245 | 4890 | 1.01119e+06 | 16164 | 0.0992012 | 2.81945 | 3(Loss) | true |
| simdjson (ondemand) | 647.858 | 0.109405 | 2820.81ms | 18245 | 2560 | 2.21026e+06 | 26857.4 | 0.0963767 | 4.68719 | 4(Loss) | true |
