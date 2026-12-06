
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16508.3 | 0.0198715 | 3436.91ms | 466906 | 1280 | 36772.8 | 26972.9 | 0.0141742 | 0.312304 | 1.63035 | 0.0987566 | 1.98498e-05 | 7.61328e-07 | 2.97838e-07 | 1(Win) | true |
| simdjson (stage-1) | 14175 | 0.00880443 | 3871.65ms | 466906 | 4890 | 37404.8 | 31412.9 | 0.00460325 | 0.363559 | 1.93522 | 0.0728777 | 2.67313e-05 | 1.87371e-06 | 1.15848e-06 | 2(Loss) | true |
