
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16490.8 | 0.108638 | 4401.48ms | 631514 | 160 | 251864 | 36521 | 0.00484334 | 0.310161 | 1.69627 | 0.0983938 | 2.24757e-05 | 3.23627e-06 | 2.86019e-06 | 1(Win) | true |
| simdjson (stage-1) | 15152.1 | 0.0243316 | 4698.31ms | 631514 | 4890 | 457375 | 39747.5 | 0.126555 | 0.337728 | 1.59421 | 0.0666637 | 2.2167e-05 | 4.3143e-06 | 3.64237e-06 | 2(Loss) | true |
