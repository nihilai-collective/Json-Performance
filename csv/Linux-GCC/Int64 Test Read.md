
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2661.34 | 0.0873862 | 747.783ms | 1313 | 2560 | 432.767 | 470.505 | 0.262123 | 2.13138 | 10.1577 | 2.49276 | 0.000766077 | 7.40789e-05 | 0 | 1(Win) | true |
| simdjson (stage-1) | 1229.31 | 0.0652261 | 801.32ms | 1313 | 2560 | 1130.04 | 1018.6 | 0.065044 | 4.40898 | 24.92 | 5.68926 | 0.00141523 | 7.40789e-05 | 1.78503e-06 | 2(Loss) | true |
