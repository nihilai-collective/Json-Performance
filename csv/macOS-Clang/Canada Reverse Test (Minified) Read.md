
----
### Canada Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (generic) | 613.359 | 0.219245 | 5054.49ms | 2090234 | 30 | 1.52315e+09 | 3.24998e+06 | 0.000597949 | 1(Win) | true |
| simdjson (ondemand) DID NOT CONVERGE | 402.414 | 0.841012 | 7820.51ms | 2090234 | 80 | 1.38848e+11 | 4.95361e+06 | 6.07704 | -(Loss) | false |
