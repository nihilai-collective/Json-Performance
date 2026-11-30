
----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2189.08 | 0.165015 | 763.726ms | 905 | 4890 | 2069.8 | 394.264 | 0.107009 | 2.56708 | 9.5326 | 0.950279 | 0.00397948 | 0.000135353 | 5.37798e-05 | 1(Win) | true |
| Glaze | 222.68 | 0.151206 | 1123.58ms | 905 | 320 | 10990.7 | 3875.85 | 0.133778 | 23.0255 | 112.869 | 22.9381 | 0.0748653 | 0.000151934 | 6.90608e-06 | 2(Loss) | true |
