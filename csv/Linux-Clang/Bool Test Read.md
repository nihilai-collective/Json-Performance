
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 1503.37 | 0.0494458 | 763.988ms | 905 | 640 | 51.5705 | 574.092 | 0.0622878 | 3.66201 | 12.926 | 2.93923 | 0.0013674 | 5.17956e-05 | 0 | 1(Win) | true |
| simdjson (stage-1) | 1084.58 | 0.0719244 | 805.869ms | 905 | 2560 | 838.62 | 795.768 | 0.559225 | 4.98227 | 23.9227 | 5.47182 | 0.0102974 | 0.000131215 | 5.95649e-05 | 2(Loss) | true |
