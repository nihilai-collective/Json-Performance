
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1821.32 | 0.107955 | 261.613ms | 4215 | 40 | 227.074 | 2207.05 | 0.000755162 | 1.34256 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1291.92 | 0.107457 | 357.426ms | 4215 | 30 | 335.357 | 3111.43 | 0.436257 | 1.89966 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1291.69 | 0.0812355 | 359.879ms | 4215 | 40 | 255.641 | 3112 | 0.288965 | 1.90015 | 2(Tie) | true |
| simdjson (ondemand) | 804.951 | 0.14132 | 557.448ms | 4215 | 30 | 1494.12 | 4993.77 | 0.45058 | 3.0581 | 4(Loss) | true |
