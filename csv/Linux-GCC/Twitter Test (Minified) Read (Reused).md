
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2962.27 | 0.108463 | 8815.28ms | 466906 | 640 | 1.70118e+07 | 150316 | 0.115841 | 1.7048 | 6.14941 | 1.02199 | 0.00804837 | 5.04752e-05 | 2.72405e-06 | 1(Win) | true |
| simdjson (ondemand) | 2792.37 | 0.0628876 | 9312.37ms | 466906 | 1280 | 1.28722e+07 | 159462 | 0.088484 | 1.81327 | 6.64503 | 1.00164 | 0.00755777 | 0.000347738 | 4.79553e-06 | 2(Loss) | true |
