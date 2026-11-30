
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 780.981 | 0.0670405 | 6977.75ms | 1834197 | 160 | 3.6075e+08 | 2.23978e+06 | 0.0499578 | 6.42456 | 26.4197 | 5.50002 | 0.0324344 | 0.0826082 | 0.00218574 | 1(Win) | true |
| simdjson (reflection) | 673.083 | 0.0999543 | 8128.92ms | 1834197 | 80 | 5.39819e+08 | 2.59883e+06 | 0.152987 | 7.42508 | 32.2493 | 5.95005 | 0.0312796 | 0.135894 | 0.00462838 | 2(Loss) | true |
| Jsonifier (two-stage) | 669.612 | 0.0703115 | 8165.59ms | 1834197 | 160 | 5.39782e+08 | 2.6123e+06 | 0.0352018 | 7.49736 | 30.7078 | 5.98818 | 0.0407221 | 0.146121 | 0.00471898 | 3(Loss) | true |
| Glaze | 644.759 | 0.127817 | 8450.11ms | 1834197 | 30 | 3.6074e+08 | 2.71299e+06 | 0.175049 | 7.79969 | 32.3749 | 6.32347 | 0.0345359 | 0.08168 | 0.000950298 | 4(Loss) | true |
| simdjson (ondemand) | 548.721 | 0.0925279 | 9974.96ms | 1834197 | 80 | 6.96025e+08 | 3.18783e+06 | 0.188837 | 9.15253 | 37.5365 | 7.14861 | 0.0375926 | 0.147367 | 0.00521121 | 5(Loss) | true |
