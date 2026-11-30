
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2567.43 | 0.665244 | 1065.89ms | 25388 | 160 | 629712 | 9430.4 | 2.64716 | 1(Win) | true |
| Jsonifier (two-stage) | 2114.21 | 0.757719 | 1256.44ms | 25388 | 320 | 2.40951e+06 | 11452 | 2.52622 | 2(Loss) | true |
| simdjson (reflection) | 1695.8 | 0.800296 | 1309.03ms | 25388 | 320 | 4.17794e+06 | 14277.6 | 0.117529 | 3(Loss) | true |
| Glaze | 1610.73 | 0.296577 | 1558.21ms | 25388 | 640 | 1.27193e+06 | 15031.6 | 0.457121 | 4(Loss) | true |
| simdjson (ondemand) | 1339.63 | 0.567407 | 1944.61ms | 25388 | 160 | 1.68267e+06 | 18073.6 | 0.493305 | 5(Loss) | true |
