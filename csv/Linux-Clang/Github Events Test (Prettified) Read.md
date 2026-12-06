
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17261.4 | 0.0822108 | 1091.55ms | 65103 | 80 | 699.513 | 3596.86 | 0.0963572 | 0.302043 | 1.60664 | 0.0909328 | 3.07206e-05 | 5.18409e-06 | 3.26406e-06 | 1(Win) | true |
| simdjson (stage-1) | 16091.9 | 0.057419 | 1114.57ms | 65103 | 2560 | 12564.3 | 3858.28 | 0.161011 | 0.322787 | 1.50234 | 0.0631154 | 3.75067e-05 | 4.33808e-06 | 2.31604e-06 | 2(Loss) | true |
