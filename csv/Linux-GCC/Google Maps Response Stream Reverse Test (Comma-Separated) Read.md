
----
### Google Maps Response Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 805.182 | 0.0589627 | 7915.26ms | 4203058 | 40 | 3.44634e+08 | 4.97819e+06 | 0.186099 | 6.28523 | 28.9094 | 5.85486 | 0.0262695 | 0.0886754 | 0.00663199 | 1(Win) | true |
| simdjson (ondemand) | 618.027 | 0.110966 | 10142.3ms | 4203058 | 40 | 2.07184e+09 | 6.48572e+06 | 0.00286866 | 8.19463 | 31.7435 | 6.67154 | 0.0363552 | 0.104237 | 0.00748112 | 2(Loss) | true |
