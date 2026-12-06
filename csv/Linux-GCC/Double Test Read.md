
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 3055.79 | 0.0775468 | 757.025ms | 1811 | 1280 | 245.882 | 565.191 | 0.158985 | 1.81068 | 9.01436 | 2.35726 | 0.000552181 | 7.37679e-05 | 3.88252e-06 | 1(Win) | true |
| simdjson (stage-1) | 1350.42 | 0.0673182 | 830.79ms | 1811 | 80 | 59.2998 | 1278.94 | 0.13604 | 4.00861 | 20.8564 | 4.96135 | 0.000911099 | 0.00015185 | 4.83158e-05 | 2(Loss) | true |
