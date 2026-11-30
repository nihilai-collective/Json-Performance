
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1480.81 | 0.121391 | 87.8355ms | 1313 | 4890 | 5152.48 | 845.603 | 0.081035 | 2.00898 | 1(Win) | true |
| Glaze | 407.28 | 0.0592361 | 309.69ms | 1313 | 4890 | 16219 | 3074.48 | 0.136961 | 7.3399 | 2(Loss) | true |
| simdjson (ondemand) | 366.532 | 0.060753 | 343.645ms | 1313 | 4890 | 21064.5 | 3416.28 | 0.00311002 | 8.21537 | 3(Loss) | true |
