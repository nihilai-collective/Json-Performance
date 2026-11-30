
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 869.344 | 0.0663597 | 816.204ms | 905 | 4890 | 2122.42 | 992.79 | 0.0541815 | 6.14404 | 28.2088 | 4.59448 | 0.00250867 | 0.000157498 | 3.99959e-05 | 1(Win) | true |
| simdjson (ondemand) | 530.84 | 0.135068 | 882.056ms | 905 | 2560 | 12345.7 | 1625.87 | 0.0263631 | 9.80072 | 50.8144 | 9.59227 | 0.0237323 | 0.000138985 | 1.68336e-05 | 2(Loss) | true |
