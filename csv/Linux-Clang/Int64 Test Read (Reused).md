
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1864.57 | 0.230304 | 794.194ms | 1313 | 2560 | 6123.74 | 671.563 | 0.138162 | 2.89855 | 15.5103 | 2.60701 | 0.00121591 | 0.00010978 | 1.84454e-05 | 1(Win) | true |
| Glaze | 1081.76 | 0.258664 | 838.447ms | 1313 | 640 | 5737.48 | 1157.54 | 0.0596989 | 4.83788 | 25.5308 | 3.30998 | 0.000891327 | 8.33016e-05 | 1.66603e-05 | 2(Loss) | true |
| simdjson (ondemand) | 375.198 | 0.0553309 | 1061.05ms | 1313 | 4890 | 16674.5 | 3337.37 | 0.233841 | 13.6563 | 55.38 | 10.7395 | 0.000978106 | 0.000168054 | 3.37976e-05 | 3(Loss) | true |
