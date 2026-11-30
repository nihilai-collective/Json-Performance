
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 742.894 | 0.119347 | 956.369ms | 1811 | 640 | 4927.08 | 2324.83 | 0.164597 | 6.92508 | 32.4103 | 6.61844 | 0.00161082 | 0.000106122 | 1.9844e-05 | 1(Win) | true |
| simdjson (ondemand) | 443.054 | 0.0786329 | 1115.41ms | 1811 | 2560 | 24053.2 | 3898.18 | 0.544549 | 11.6464 | 57.8609 | 11.5036 | 0.000646224 | 0.000193695 | 6.92383e-05 | 2(Loss) | true |
