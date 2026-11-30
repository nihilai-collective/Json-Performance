
----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 534.021 | 0.13459 | 835.021ms | 4604 | 2560 | 313488 | 8222 | 0.26928 | 1(Win) | true |
| Jsonifier | 502.692 | 0.628931 | 915.234ms | 4604 | 640 | 1.93131e+06 | 8734.4 | 1.27498 | 2(Loss) | true |
| Jsonifier (two-stage) | 464.646 | 0.840852 | 963.174ms | 4604 | 160 | 1.01015e+06 | 9449.6 | 0.819392 | 3(Loss) | true |
| Glaze | 433.591 | 0.26212 | 1095.94ms | 4604 | 160 | 112728 | 10126.4 | 0.0158028 | 4(Loss) | true |
| simdjson (ondemand) | 356.957 | 0.446895 | 1227.4ms | 4604 | 1280 | 3.86775e+06 | 12300.4 | 1.50855 | 5(Loss) | true |
