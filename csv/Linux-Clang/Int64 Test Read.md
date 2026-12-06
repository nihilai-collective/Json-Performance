
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2779.06 | 0.0872267 | 744.387ms | 1313 | 640 | 98.8582 | 450.575 | 0.0208024 | 2.056 | 10.166 | 2.64737 | 0.000810406 | 4.76009e-05 | 0 | 1(Win) | true |
| simdjson (stage-1) | 969.6 | 0.134256 | 827.485ms | 1313 | 30 | 90.1851 | 1291.43 | 0.0335657 | 5.52435 | 23.1013 | 5.15918 | 0.00134552 | 0.000101549 | 0 | 2(Loss) | true |
