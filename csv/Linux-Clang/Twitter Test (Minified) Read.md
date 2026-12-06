
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 2346.39 | 0.0725965 | 5041.22ms | 466906 | 1280 | 2.42942e+07 | 189771 | 0.091543 | 2.16853 | 7.74787 | 1.19087 | 0.00953598 | 0.00699208 | 2.93973e-05 | 1(Win) | true |
| Jsonifier (generic) | 2233.55 | 0.194505 | 5307.01ms | 466906 | 160 | 2.40574e+07 | 199358 | 0.247245 | 2.27706 | 7.47483 | 1.31917 | 0.0141617 | 0.00381027 | 2.66917e-05 | 2(Loss) | true |
