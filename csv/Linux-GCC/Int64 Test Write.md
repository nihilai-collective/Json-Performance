
----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1677 | 0.089089 | 78.7019ms | 1313 | 320 | 141.599 | 746.675 | 0.00920664 | 1.42349 | 1(Win) | true |
| simdjson (reflection) | 375.542 | 0.168478 | 343.148ms | 1313 | 2560 | 80786.8 | 3334.31 | 0.34279 | 6.54128 | 2(Loss) | true |
| Glaze | 316.463 | 0.0832257 | 419.439ms | 1313 | 40 | 433.769 | 3956.78 | 0.163066 | 7.77409 | 3(Loss) | true |
