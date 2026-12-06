
----
### Apache Builds Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1617.14 | 0.0375616 | 913.343ms | 3370 | 4890 | 2724.96 | 1987.38 | 0.0649424 | 3.24607 | 13.17 | 2.53739 | 0.00327908 | 4.17493e-05 | 5.21867e-06 | 1(Win) | true |
| simdjson (ondemand) | 908.852 | 0.049406 | 1069.82ms | 3370 | 2560 | 7813.99 | 3536.2 | 0.131875 | 5.75135 | 23.0092 | 4.62196 | 0.00892155 | 4.74082e-05 | 4.98424e-06 | 2(Loss) | true |
