
----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1210.81 | 0.587159 | 1448.41ms | 18245 | 320 | 2.27821e+06 | 14370.3 | 0.0152247 | 2.03922 | 1(Win) | true |
| Jsonifier | 1084.55 | 0.129178 | 1626.44ms | 18245 | 30 | 12885.1 | 16043.3 | 0.0623701 | 2.27751 | 2(Loss) | true |
| Glaze | 485.866 | 0.395289 | 3586.11ms | 18245 | 320 | 6.41259e+06 | 35811.9 | 0.146385 | 5.09053 | 3(Loss) | true |
| simdjson (ondemand) | 347.348 | 0.160256 | 5048.27ms | 18245 | 1280 | 8.24894e+06 | 50093.2 | 0.192861 | 7.12268 | 4(Loss) | true |
