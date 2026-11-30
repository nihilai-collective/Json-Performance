
----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 5726.17 | 0.184733 | 5555.63ms | 631514 | 160 | 6.04012e+06 | 105177 | 0.0757574 | 1(Win) | true |
| simdjson (ondemand) | 4861.97 | 0.216281 | 6683.61ms | 631514 | 80 | 5.74205e+06 | 123871 | 0.0415783 | 2(Loss) | true |
| Jsonifier | 4744.41 | 0.39134 | 6438.93ms | 631514 | 1280 | 3.15879e+08 | 126941 | 0.15206 | 3(Loss) | true |
| Glaze | 2750.18 | 0.130161 | 5767.17ms | 631514 | 320 | 2.59989e+07 | 218989 | 0.078544 | 4(Loss) | true |
