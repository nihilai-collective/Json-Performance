
----
### CitmCatalog Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1501.39 | 0.0964824 | 9597.95ms | 4525119 | 40 | 3.07631e+08 | 2.87433e+06 | 0.202145 | 3.3632 | 17.0712 | 3.19227 | 0.0105883 | 0.0771441 | 0.000944406 | 1(Win) | true |
| simdjson (ondemand) | 991.158 | 0.117607 | 6880.17ms | 4525119 | 30 | 7.86616e+08 | 4.35399e+06 | 0.407232 | 5.0773 | 21.5332 | 4.26824 | 0.0166804 | 0.094346 | 0.00171193 | 2(Loss) | true |
