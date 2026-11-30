
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 3101.73 | 0.109625 | 763.559ms | 1811 | 320 | 119.234 | 556.819 | 0.0280533 | 1.77759 | 8.79293 | 2.35726 | 0.000811016 | 9.31806e-05 | 8.62783e-06 | 1(Win) | true |
| simdjson (stage-1) | 1334.24 | 0.0481769 | 841.009ms | 1811 | 4890 | 1901.75 | 1294.44 | 0.0207857 | 3.96838 | 20.8564 | 4.96135 | 0.000905283 | 0.000116421 | 5.75894e-06 | 2(Loss) | true |
