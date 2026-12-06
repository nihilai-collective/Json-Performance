
----
### Twitter Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 914.566 | 0.0736008 | 6313.19ms | 466906 | 640 | 8.21816e+07 | 486872 | 0.225375 | 5.569 | 21.0569 | 4.09173 | 0.0283753 | 0.00666194 | 3.18218e-05 | 1(Win) | true |
| simdjson (ondemand) | 427.891 | 0.103382 | 6582.51ms | 466906 | 320 | 3.70369e+08 | 1.04063e+06 | 0.165542 | 11.7936 | 47.3051 | 9.65554 | 0.0736432 | 0.00537736 | 9.96386e-05 | 2(Loss) | true |
