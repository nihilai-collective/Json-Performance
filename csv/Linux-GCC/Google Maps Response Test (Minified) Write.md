
----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13750.3 | 0.0810875 | 86.7779ms | 11812 | 640 | 282.43 | 819.241 | 0.0759664 | 0.174096 | 1(Win) | true |
| simdjson (reflection) | 11178.2 | 0.301679 | 105.43ms | 11812 | 2560 | 23661.3 | 1007.75 | 0.120559 | 0.215609 | 2(Loss) | true |
| Glaze | 3857.92 | 0.123989 | 300.4ms | 11812 | 80 | 1048.56 | 2919.91 | 0.283774 | 0.635982 | 3(Loss) | true |
