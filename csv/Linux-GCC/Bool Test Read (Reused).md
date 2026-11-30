
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2577.72 | 0.0782919 | 748.213ms | 905 | 4890 | 336.023 | 334.821 | 0.146043 | 2.19807 | 10.7934 | 1.72818 | 0.00110542 | 0.000128123 | 3.84142e-05 | 1(Win) | true |
| Glaze | 1874.29 | 0.0648418 | 761.638ms | 905 | 1280 | 114.115 | 460.481 | 0.00780373 | 2.98333 | 13.6652 | 2.06519 | 0.00115763 | 6.73343e-05 | 4.05732e-05 | 2(Loss) | true |
| simdjson (reflection) | 1168.21 | 0.24912 | 794.277ms | 905 | 40 | 135.497 | 738.8 | 0.0315728 | 4.56 | 22.7326 | 5.37127 | 0.00439227 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 472.438 | 0.0720325 | 901.657ms | 905 | 4890 | 8467.86 | 1826.85 | 0.360976 | 10.9091 | 50.1293 | 9.45304 | 0.0705637 | 8.92565e-05 | 1.42358e-05 | 4(Loss) | true |
