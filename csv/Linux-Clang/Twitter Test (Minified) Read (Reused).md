
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2767.62 | 0.0895026 | 9436.77ms | 466906 | 1280 | 2.65416e+07 | 160888 | 0.198932 | 1.83664 | 6.60839 | 1.12175 | 0.00882817 | 6.1947e-05 | 2.25069e-05 | 1(Win) | true |
| simdjson (ondemand) | 2714.09 | 0.16943 | 9573.43ms | 466906 | 320 | 2.47254e+07 | 164061 | 0.00639774 | 1.86558 | 6.88446 | 0.994647 | 0.0078547 | 0.00042882 | 2.92886e-05 | 2(Loss) | true |
