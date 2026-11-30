
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1288.41 | 0.129021 | 857.895ms | 1811 | 2560 | 7657.52 | 1340.49 | 0.489877 | 4.07416 | 20.3158 | 3.92987 | 0.000954022 | 0.000108495 | 1.4883e-05 | 1(Win) | true |
| Glaze | 860.155 | 0.0667715 | 927.043ms | 1811 | 4890 | 8789.71 | 2007.9 | 0.25554 | 5.99581 | 29.0337 | 4.45334 | 0.0011344 | 0.000124325 | 3.38761e-05 | 2(Loss) | true |
| simdjson (ondemand) | 438.243 | 0.0545966 | 1122.59ms | 1811 | 4890 | 22638.4 | 3940.97 | 0.487719 | 11.6667 | 58.2435 | 11.2082 | 0.000624224 | 0.000146684 | 3.9748e-05 | 3(Loss) | true |
