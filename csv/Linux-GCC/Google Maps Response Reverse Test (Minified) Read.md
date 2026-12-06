
----
### Google Maps Response Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 819.07 | 0.0830344 | 2109.43ms | 11812 | 320 | 41732.2 | 13753.2 | 0.0636947 | 6.23932 | 29.0667 | 5.79584 | 0.0152663 | 3.41284e-05 | 1.24344e-05 | 1(Win) | true |
| simdjson (ondemand) | 706.069 | 0.0242333 | 2336.59ms | 11812 | 4890 | 73095.1 | 15954.3 | 0.0344398 | 7.28712 | 31.4009 | 6.15205 | 0.0130443 | 9.18618e-05 | 5.64398e-05 | 2(Loss) | true |
