
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2529.48 | 0.0923242 | 750.086ms | 1213 | 4890 | 871.763 | 457.33 | 0.137932 | 2.23058 | 10.5004 | 2.53339 | 0.000830303 | 0.000132174 | 2.69743e-05 | 1(Win) | true |
| simdjson (stage-1) | 1180.85 | 0.155889 | 807.367ms | 1213 | 320 | 746.306 | 979.641 | 0.204894 | 4.55257 | 26.6447 | 5.9934 | 0.00127525 | 0.000128813 | 1.28813e-05 | 2(Loss) | true |
