
----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1584.85 | 0.0684796 | 986.795ms | 4215 | 4890 | 14752 | 2536.35 | 0.0708645 | 3.24372 | 13.5466 | 2.77438 | 0.00109168 | 0.000126775 | 7.06407e-05 | 1(Win) | true |
| Glaze | 867.189 | 0.168792 | 1204.54ms | 4215 | 30 | 1836.52 | 4635.37 | 0.00287635 | 5.88166 | 29.5547 | 5.80925 | 0.00393832 | 3.16331e-05 | 0 | 2(Loss) | true |
