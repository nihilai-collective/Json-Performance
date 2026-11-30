
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 967.63 | 0.145344 | 804.207ms | 905 | 2560 | 4302.44 | 891.948 | 0.0459194 | 5.47747 | 26.8022 | 4.48398 | 0.00293767 | 0.000153229 | 9.92749e-06 | 1(Win) | true |
| simdjson (ondemand) | 550.946 | 0.146743 | 877.571ms | 905 | 1280 | 6764.01 | 1566.53 | 0.242112 | 9.60312 | 50.1282 | 9.45304 | 0.0231716 | 0.000258978 | 0.000141575 | 2(Loss) | true |
