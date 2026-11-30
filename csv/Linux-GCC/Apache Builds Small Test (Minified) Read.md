
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2968.22 | 0.0785638 | 798.432ms | 2632 | 2560 | 1129.97 | 845.649 | 0.10931 | 1.81211 | 7.10752 | 1.27356 | 0.000760917 | 4.80861e-05 | 2.21136e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2029.58 | 0.0505819 | 839.697ms | 2632 | 4890 | 1913.63 | 1236.74 | 0.264982 | 2.6066 | 10.3883 | 1.67211 | 0.00112024 | 6.27016e-05 | 3.06127e-05 | 2(Loss) | true |
| Glaze | 2009.18 | 0.0641054 | 856.739ms | 2632 | 320 | 205.245 | 1249.3 | 0.0784823 | 2.64482 | 11.0171 | 2.11968 | 0.000745631 | 1.5435e-05 | 0 | 3(Loss) | true |
| simdjson (reflection) | 1783.41 | 0.0759898 | 860.073ms | 2632 | 2560 | 2928.32 | 1407.45 | 0.0578337 | 2.96707 | 9.50456 | 1.56345 | 0.00209872 | 4.77892e-05 | 1.05374e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1712.11 | 0.187555 | 864.598ms | 2632 | 30 | 226.823 | 1466.07 | 0.328597 | 3.08961 | 10.3822 | 1.95023 | 0.00192503 | 1.26646e-05 | 0 | 5(Loss) | true |
