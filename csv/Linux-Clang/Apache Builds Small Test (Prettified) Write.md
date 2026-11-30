
----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10145.1 | 0.393384 | 764.16ms | 3643 | 2560 | 4646 | 342.454 | 0.166146 | 0.558376 | 1.82075 | 0.309361 | 0.000281469 | 3.18462e-05 | 5.68299e-06 | 1(Win) | true |
| Glaze | 3572.62 | 0.157172 | 834.309ms | 3682 | 4890 | 11669.6 | 982.872 | 0.141699 | 1.46746 | 4.48289 | 0.745247 | 0.000327298 | 4.47654e-05 | 6.2205e-06 | 2(Loss) | true |
