
----
### Apache Builds Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1549.63 | 0.10806 | 928.538ms | 3370 | 1280 | 6428.95 | 2073.96 | 0.0253075 | 3.38413 | 13.3116 | 2.6089 | 0.00372241 | 4.2424e-05 | 1.34458e-05 | 1(Win) | true |
| simdjson (ondemand) | 919.979 | 0.11076 | 1071.87ms | 3370 | 640 | 9581.8 | 3493.43 | 0.0222342 | 5.65761 | 24.1237 | 4.57775 | 0.00797431 | 0.00011174 | 5.00742e-05 | 2(Loss) | true |
