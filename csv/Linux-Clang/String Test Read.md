
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1293.73 | 0.0670735 | 315.674ms | 4215 | 80 | 347.458 | 3107.1 | 0.0515215 | 1.89661 | 1(Win) | true |
| Glaze | 932.669 | 0.383734 | 434.601ms | 4215 | 1280 | 350116 | 4309.93 | 0.435535 | 2.63742 | 2(Loss) | true |
| simdjson (ondemand) | 766.144 | 0.54169 | 530.91ms | 4215 | 640 | 516959 | 5246.71 | 0.364678 | 3.21463 | 3(Loss) | true |
