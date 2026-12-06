
----
### Discord Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 779.775 | 0.0468541 | 7963.43ms | 56369 | 1280 | 1.33551e+06 | 68940 | 0.0157295 | 6.54082 | 31.2713 | 6.692 | 0.00856191 | 2.58204e-05 | 1.52178e-05 | 1(Win) | true |
| simdjson (ondemand) | 203.74 | 0.167728 | 7000.78ms | 56369 | 80 | 1.56685e+07 | 263855 | 0.13558 | 24.9828 | 137.631 | 27.624 | 0.0364919 | 0.000108881 | 7.53961e-05 | 2(Loss) | true |
