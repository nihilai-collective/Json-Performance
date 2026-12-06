
----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 23217.6 | 0.0813294 | 390.155ms | 94370 | 40 | 397.549 | 3876.3 | 0.0318072 | 0.105864 | 1(Win) | true |
| Glaze | 5267.47 | 0.127852 | 1745.96ms | 94370 | 1280 | 610790 | 17085.7 | 0.0370879 | 0.469313 | 2(Loss) | true |
| simdjson (reflection) | 544.987 | 0.325999 | 8303.77ms | 94370 | 30 | 8.6946e+06 | 165138 | 0.205204 | 4.54172 | 3(Loss) | true |
