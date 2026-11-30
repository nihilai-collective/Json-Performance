
----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8850.95 | 0.309985 | 778.77ms | 4300 | 4890 | 10086.7 | 463.317 | 0.299734 | 0.624096 | 1.44721 | 0.23093 | 0.000236553 | 6.04461e-05 | 2.4635e-05 | 1(Win) | true |
| Glaze | 3047.81 | 0.236346 | 870.532ms | 4300 | 4890 | 49450.2 | 1345.49 | 0.471564 | 1.70785 | 3.7554 | 0.630941 | 0.000241309 | 5.31697e-05 | 1.02725e-05 | 2(Loss) | true |
