
----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4079.74 | 0.0729522 | 9839.51ms | 6661989 | 320 | 4.13019e+08 | 1.5573e+06 | 0.034109 | 1.22195 | 3.78854 | 0.377336 | 0.00153845 | 0.0284676 | 0.000269076 | 1(Win) | true |
| Glaze | 3918.16 | 0.0910847 | 5075.56ms | 6661897 | 80 | 1.74506e+08 | 1.62149e+06 | 0.178185 | 1.28732 | 4.22891 | 0.468988 | 7.53108e-05 | 0.0244866 | 0.000369185 | 2(Loss) | true |
