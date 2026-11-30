
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2395 | 0.107969 | 2989.03ms | 56369 | 1280 | 751751 | 22445.8 | 0.0203226 | 2.09823 | 8.90347 | 1.86331 | 0.00337201 | 4.60276e-05 | 2.4379e-05 | 1(Win) | true |
| Glaze | 1926.87 | 0.0817816 | 3547.53ms | 56369 | 2560 | 1.33269e+06 | 27899 | 0.0940294 | 2.61772 | 11.677 | 2.346 | 0.00677892 | 5.20704e-05 | 2.12536e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1778.68 | 0.0763962 | 3779.5ms | 56369 | 2560 | 1.36479e+06 | 30223.3 | 0.00788987 | 2.82832 | 13.0203 | 2.31488 | 0.00436025 | 5.77112e-05 | 2.95417e-05 | 3(Loss) | true |
| simdjson (ondemand) | 916.685 | 0.131267 | 6625.24ms | 56369 | 640 | 3.79255e+06 | 58643.5 | 0.0978396 | 5.42837 | 22.4119 | 3.60815 | 0.0128127 | 8.42385e-05 | 3.64507e-05 | 4(Loss) | true |
