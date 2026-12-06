
----
### Twitter Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 680 | 0.0906761 | 8549.39ms | 466906 | 640 | 2.25636e+08 | 654818 | 1.29171 | 3.64063 | 1(Win) | true |
| simdjson (ondemand) DID NOT CONVERGE | 233.453 | 0.908085 | 5895.61ms | 466906 | 80 | 2.39996e+10 | 1.90735e+06 | 2.62287 | 10.6048 | -(Loss) | false |
