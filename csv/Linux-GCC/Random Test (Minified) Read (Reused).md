
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1749.11 | 0.150108 | 8203.31ms | 461466 | 1280 | 1.82586e+08 | 251608 | 2.10788 | 1.41528 | 1(Win) | true |
| Jsonifier (two-stage) | 1489.72 | 0.207999 | 9431.07ms | 461466 | 320 | 1.20822e+08 | 295418 | 0.00832015 | 1.66173 | 2(Loss) | true |
| simdjson (reflection) | 1448.07 | 0.135619 | 9868.73ms | 461466 | 80 | 1.35903e+07 | 303914 | 0.375346 | 1.7095 | 3(Loss) | true |
| simdjson (ondemand) | 1313.83 | 0.410588 | 5017.63ms | 461466 | 30 | 5.67458e+07 | 334966 | 1.23841 | 1.88411 | 4(Loss) | true |
| Glaze | 1172.71 | 0.311299 | 5616.61ms | 461466 | 30 | 4.09429e+07 | 375276 | 0.7791 | 2.11102 | 5(Loss) | true |
