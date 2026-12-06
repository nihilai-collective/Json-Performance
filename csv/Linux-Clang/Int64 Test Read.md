
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 726.717 | 0.0366292 | 888.496ms | 1313 | 1280 | 509.875 | 1723.06 | 0.125934 | 7.25625 | 35.9962 | 6.82864 | 0.0010252 | 8.92517e-05 | 4.76009e-06 | 1(Win) | true |
| simdjson (ondemand) | 373.486 | 0.0483351 | 1052.46ms | 1313 | 1280 | 3361.37 | 3352.67 | 0.0280481 | 13.9471 | 56.6771 | 11.0312 | 0.00156964 | 0.000146968 | 3.03456e-05 | 2(Loss) | true |
