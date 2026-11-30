
----
### Google Maps Response Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 844.301 | 0.0592645 | 2077.26ms | 11812 | 640 | 40015 | 13342.2 | 0.0964289 | 6.06363 | 28.5474 | 5.77845 | 0.0145621 | 4.37849e-05 | 2.01067e-05 | 1(Win) | true |
| simdjson (ondemand) | 715.133 | 0.0424607 | 2313.33ms | 11812 | 1280 | 57260.8 | 15752 | 0.0030749 | 7.1043 | 31.4224 | 6.14875 | 0.0133338 | 6.786e-05 | 3.53851e-05 | 2(Loss) | true |
