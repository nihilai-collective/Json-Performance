
----
### Twitter Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 965.84 | 0.134544 | 6176.47ms | 466906 | 160 | 6.156e+07 | 461025 | 0.0130318 | 5.23733 | 20.1639 | 3.9089 | 0.0239618 | 0.00031678 | 2.6598e-05 | 1(Win) | true |
| simdjson (ondemand) | 415.753 | 0.177244 | 6926.64ms | 466906 | 160 | 5.76567e+08 | 1.07101e+06 | 0.0402831 | 12.1661 | 51.0725 | 9.24985 | 0.0642651 | 0.000715588 | 6.29543e-05 | 2(Loss) | true |
