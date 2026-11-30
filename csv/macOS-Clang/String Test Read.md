
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1001.78 | 0.124672 | 381.643ms | 4215 | 40 | 1001.02 | 4012.57 | 0.068695 | 1(Win) | true |
| Glaze | 782.279 | 0.185303 | 530.558ms | 4215 | 2560 | 232101 | 5138.5 | 1.04572 | 2(Loss) | true |
| simdjson (ondemand) | 579.616 | 0.739296 | 652.657ms | 4215 | 1280 | 3.36481e+06 | 6935.17 | 0.969575 | 3(Loss) | true |
