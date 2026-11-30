
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 648.123 | 0.0815163 | 910.9ms | 1313 | 1280 | 3174.78 | 1932 | 0.120932 | 8.03511 | 36.4326 | 6.76923 | 0.00078363 | 0.000134473 | 3.86757e-05 | 1(Win) | true |
| simdjson (ondemand) | 375.408 | 0.138367 | 1059.46ms | 1313 | 320 | 6816.07 | 3335.5 | 0.0185539 | 13.873 | 56.6771 | 11.0312 | 0.000844916 | 0.000280845 | 0.000154703 | 2(Loss) | true |
