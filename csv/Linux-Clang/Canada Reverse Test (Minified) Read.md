
----
### Canada Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 774.772 | 0.0555793 | 8011.64ms | 2090234 | 160 | 3.27181e+08 | 2.57289e+06 | 0.163404 | 6.50713 | 32.7204 | 6.50327 | 0.027581 | 0.156081 | 0.00102647 | 1(Win) | true |
| simdjson (ondemand) | 688.423 | 0.145739 | 9003.06ms | 2090234 | 30 | 5.34255e+08 | 2.89561e+06 | 0.0128949 | 7.296 | 36.0399 | 6.60196 | 0.0232182 | 0.182267 | 0.0013501 | 2(Loss) | true |
