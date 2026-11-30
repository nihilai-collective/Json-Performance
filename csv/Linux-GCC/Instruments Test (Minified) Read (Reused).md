
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2702.6 | 0.0737211 | 4003.53ms | 108313 | 2560 | 2.03246e+06 | 38220.7 | 0.610902 | 0.915416 | 1(Win) | true |
| Jsonifier (two-stage) | 2215.83 | 0.20068 | 4722.57ms | 108313 | 640 | 5.60113e+06 | 46616.9 | 0.330473 | 1.11663 | 2(Loss) | true |
| Glaze | 1768.12 | 0.125023 | 6058.33ms | 108313 | 1280 | 6.82857e+06 | 58421.1 | 0.129163 | 1.3996 | 3(Loss) | true |
| simdjson (reflection) | 1594.75 | 0.10845 | 6688.46ms | 108313 | 1280 | 6.31606e+06 | 64772.3 | 0.300897 | 1.55179 | 4(Loss) | true |
| simdjson (ondemand) | 1354.09 | 0.317163 | 8152.55ms | 108313 | 30 | 1.75612e+06 | 76284.1 | 0.0494012 | 1.82777 | 5(Loss) | true |
