
----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15883.1 | 0.0480362 | 3634.24ms | 475954 | 640 | 120608 | 28577.8 | 0.213486 | 0.316127 | 1.02214 | 0.145149 | 0.000271452 | 0.00288993 | 8.07917e-06 | 1(Win) | true |
| simdjson (reflection) | 12815.1 | 0.0340833 | 4313.15ms | 475954 | 2560 | 373085 | 35419.5 | 0.0399051 | 0.393173 | 1.27104 | 0.180557 | 0.000275665 | 0.00377974 | 6.50092e-06 | 2(Loss) | true |
| Glaze | 7377.72 | 0.131122 | 6944.08ms | 475954 | 2560 | 1.66602e+07 | 61523.8 | 0.0874225 | 0.677274 | 2.22758 | 0.324914 | 0.000265579 | 0.0170684 | 9.67711e-06 | 3(Loss) | true |
