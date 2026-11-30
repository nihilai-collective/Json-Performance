
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1769.83 | 0.182468 | 845.136ms | 2158 | 80 | 360.163 | 1162.84 | 0.106308 | 3.01312 | 10.8452 | 2.01761 | 0.000463392 | 9.84708e-05 | 4.05468e-05 | 1(Win) | true |
| simdjson (ondemand) | 1721.71 | 0.0852043 | 846.599ms | 2158 | 2560 | 2655.51 | 1195.34 | 0.098169 | 3.0882 | 12.0561 | 1.96293 | 0.00110544 | 7.04139e-05 | 2.13595e-05 | 2(Loss) | true |
