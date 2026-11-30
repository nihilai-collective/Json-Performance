
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 995.98 | 0.0299388 | 1264.79ms | 4630 | 1280 | 2254.97 | 4433.34 | 0.110791 | 5.21779 | 26.168 | 4.92829 | 0.00147628 | 8.57181e-05 | 4.33653e-05 | 1(Win) | true |
| simdjson (ondemand) | 881.43 | 0.0462366 | 1315.34ms | 4630 | 4890 | 26234.1 | 5009.49 | 0.15005 | 5.85045 | 28.2847 | 4.72225 | 0.00295039 | 6.43973e-05 | 1.84182e-05 | 2(Loss) | true |
