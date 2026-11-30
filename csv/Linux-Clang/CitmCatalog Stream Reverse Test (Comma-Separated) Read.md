
----
### CitmCatalog Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 791.926 | 0.106842 | 8546.1ms | 4525119 | 30 | 1.01694e+09 | 5.44936e+06 | 0.0769526 | 6.39774 | 31.0417 | 6.32075 | 0.0158761 | 0.0786236 | 0.0020819 | 1(Win) | true |
| simdjson (ondemand) | 521.893 | 0.0750667 | 5987.37ms | 4525119 | 40 | 1.54118e+09 | 8.26892e+06 | 0.0233505 | 9.67114 | 47.4894 | 9.03679 | 0.0268105 | 0.0948861 | 0.00618065 | 2(Loss) | true |
