
----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16549.6 | 0.101186 | 1534.6ms | 136037 | 1280 | 80536.2 | 7839.18 | 0.259287 | 0.30558 | 1.29398 | 0.215125 | 0.000251132 | 6.21384e-06 | 2.44074e-06 | 1(Win) | true |
| Glaze | 5313.66 | 0.0791201 | 3200.02ms | 136076 | 2560 | 955847 | 24422.4 | 0.232068 | 0.945302 | 4.09617 | 0.690636 | 0.00151216 | 1.12472e-05 | 5.25614e-06 | 2(Loss) | true |
