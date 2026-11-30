
----
### Discord Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 841.978 | 0.0522535 | 1299.85ms | 4857 | 1280 | 10577.3 | 5501.33 | 0.0393099 | 6.12418 | 27.0502 | 5.25345 | 0.0075635 | 4.2947e-05 | 1.23855e-05 | 1(Win) | true |
| simdjson (ondemand) | 229.881 | 0.0245835 | 2756.16ms | 4857 | 2560 | 62814.4 | 20149.6 | 0.0567855 | 22.2673 | 105.149 | 22.0949 | 0.048888 | 6.96482e-05 | 2.79075e-05 | 2(Loss) | true |
