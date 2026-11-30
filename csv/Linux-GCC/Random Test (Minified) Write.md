
----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13360.2 | 0.294786 | 3412.92ms | 461466 | 320 | 3.01728e+06 | 32940.2 | 0.120471 | 0.18513 | 1(Win) | true |
| simdjson (reflection) | 9196.65 | 0.224701 | 4807.46ms | 461466 | 640 | 7.39965e+06 | 47853.1 | 0.128712 | 0.269036 | 2(Loss) | true |
| Glaze | 3254.89 | 0.642131 | 7003.81ms | 461466 | 30 | 2.26139e+07 | 135208 | 0.104126 | 0.760407 | 3(Loss) | true |
