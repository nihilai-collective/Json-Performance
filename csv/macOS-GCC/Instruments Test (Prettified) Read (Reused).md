
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 2698.3 | 0.214582 | 7018.51ms | 183677 | 4890 | 9.4891e+07 | 64918 | 7.20381 | -(Win) | false |
| Jsonifier (two-stage) | 2310.62 | 0.204464 | 8039.64ms | 183677 | 4890 | 1.17489e+08 | 75809.9 | 2.33871 | 2(Loss) | true |
| Glaze | 1888.35 | 0.252206 | 9512.49ms | 183677 | 2560 | 1.40119e+08 | 92762.4 | 0.608014 | 3(Loss) | true |
| simdjson (reflection) | 1760.15 | 0.394796 | 5192.48ms | 183677 | 1280 | 1.97591e+08 | 99519 | 2.48895 | 4(Loss) | true |
| simdjson (ondemand) | 1689.07 | 0.418282 | 5360.03ms | 183677 | 640 | 1.2043e+08 | 103707 | 1.56898 | 5(Loss) | true |
