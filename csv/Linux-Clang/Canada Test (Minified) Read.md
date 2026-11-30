
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 814.951 | 0.262028 | 8233.55ms | 2251027 | 40 | 1.90569e+09 | 2.6342e+06 | 0.12272 | 3.03784 | 1(Win) | true |
| Jsonifier (two-stage) | 760.398 | 0.260832 | 8847.97ms | 2251027 | 40 | 2.16902e+09 | 2.82319e+06 | 0.28449 | 3.25585 | 2(Loss) | true |
| Glaze | 749.25 | 0.447792 | 8991.31ms | 2251027 | 80 | 1.3169e+10 | 2.86519e+06 | 0.302076 | 3.30431 | 3(Loss) | true |
| simdjson (ondemand) | 722.569 | 0.147806 | 9429.41ms | 2251027 | 40 | 7.71346e+08 | 2.97099e+06 | 0.0970357 | 3.42619 | 4(Loss) | true |
