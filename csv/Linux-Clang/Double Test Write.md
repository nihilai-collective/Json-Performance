
----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 375.693 | 0.101963 | 1240.44ms | 1997 | 2560 | 68394.1 | 5069.26 | 0.0410317 | 13.5498 | 58.0305 | 10.346 | 0.0173725 | 0.000105236 | 2.71892e-05 | 1(Win) | true |
| Glaze | 301.742 | 0.14874 | 1302.6ms | 1798 | 1280 | 91447.4 | 5682.69 | 0.169759 | 16.9018 | 71.2831 | 12.1485 | 0.0219993 | 0.000485783 | 0.000308068 | 2(Loss) | true |
