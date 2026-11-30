
----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7086.27 | 0.0803719 | 771.514ms | 3770 | 320 | 53.2116 | 507.369 | 0.147603 | 0.784941 | 3.13316 | 0.402387 | 0.00026691 | 1.9065e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 6661.61 | 0.285336 | 778.307ms | 3770 | 80 | 189.726 | 539.712 | 0.334703 | 0.816853 | 3.32706 | 0.353846 | 0.000318302 | 1.65782e-05 | 0 | 2(Loss) | true |
