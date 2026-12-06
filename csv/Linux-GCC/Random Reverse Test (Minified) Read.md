
----
### Random Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 833.573 | 0.0521546 | 6795.45ms | 461466 | 320 | 2.4262e+07 | 527954 | 0.0851527 | 6.08912 | 29.0736 | 5.66695 | 0.00992566 | 0.0323089 | 2.1643e-05 | 1(Win) | true |
| simdjson (ondemand) | 480.742 | 0.115651 | 5819.74ms | 461466 | 160 | 1.79339e+08 | 915436 | 0.0508904 | 10.4596 | 44.7093 | 8.88067 | 0.0327784 | 0.0585592 | 2.81711e-05 | 2(Loss) | true |
