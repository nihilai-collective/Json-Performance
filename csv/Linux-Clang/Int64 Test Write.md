
----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 329.976 | 0.0693712 | 1110.17ms | 1313 | 4890 | 33886.9 | 3794.74 | 0.0674196 | 15.4744 | 73.5057 | 15.4501 | 0.0189429 | 0.000211663 | 7.28907e-05 | 1(Win) | true |
| Glaze | 306.792 | 0.157349 | 1142.3ms | 1313 | 2560 | 105587 | 4081.51 | 0.114528 | 16.6215 | 83.2391 | 16.5392 | 0.0271661 | 0.000418293 | 0.000242467 | 2(Loss) | true |
