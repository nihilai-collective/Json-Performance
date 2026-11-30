
----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13338.7 | 0.362286 | 742.292ms | 3643 | 320 | 284.933 | 260.462 | 0.242946 | 0.445937 | 1.4403 | 0.220423 | 0.000274499 | 1.71562e-05 | 8.57809e-06 | 1(Win) | true |
| Glaze | 4248.18 | 0.320956 | 801.648ms | 3682 | 2560 | 18017.5 | 826.573 | 0.223316 | 1.26121 | 4.22868 | 0.705595 | 0.000402507 | 4.15875e-05 | 1.48527e-05 | 2(Loss) | true |
| simdjson (reflection) | 515.593 | 0.091425 | 1403.02ms | 3643 | 2560 | 97157 | 6738.33 | 0.0694874 | 9.78614 | 36.0176 | 7.55092 | 0.0140578 | 0.000164163 | 4.6e-05 | 3(Loss) | true |
