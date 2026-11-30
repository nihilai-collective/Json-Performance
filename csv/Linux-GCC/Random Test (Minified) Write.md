
----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14481.9 | 0.0349371 | 3804.09ms | 461466 | 2560 | 288566 | 30388.9 | 0.026163 | 0.346718 | 1.52472 | 0.197044 | 4.2354e-05 | 0.0089783 | 5.49793e-06 | 1(Win) | true |
| simdjson (reflection) | 11743.3 | 0.0274482 | 4514.19ms | 461466 | 2560 | 270873 | 37475.7 | 0.145238 | 0.427806 | 2.22335 | 0.309412 | 0.00163648 | 0.00739582 | 3.47458e-05 | 2(Loss) | true |
| Glaze | 4539.87 | 0.123707 | 5398.06ms | 461466 | 320 | 4.60181e+06 | 96938.4 | 0.204656 | 1.10489 | 4.66043 | 0.714538 | 0.0091283 | 0.0484951 | 1.92051e-05 | 3(Loss) | true |
