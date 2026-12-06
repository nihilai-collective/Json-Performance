
----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8329.04 | 0.0660839 | 48.1308ms | 3808 | 320 | 26.5672 | 436.016 | 0.0408696 | 0.279408 | 1(Win) | true |
| simdjson (reflection) | 8211.13 | 0.0439187 | 46.9861ms | 3808 | 640 | 24.1472 | 442.277 | 0.00247294 | 0.283792 | 2(Loss) | true |
| Jsonifier STATISTICAL TIE | 8118.52 | 0.0814713 | 48.1069ms | 3808 | 320 | 42.5011 | 447.322 | 0.0802747 | 0.286775 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 8115.06 | 0.0701979 | 47.062ms | 3808 | 320 | 31.5798 | 447.512 | 0.0572938 | 0.286964 | 3(Tie) | true |
| Glaze | 3903.12 | 0.129515 | 96.0095ms | 3808 | 30 | 43.5644 | 930.433 | 0.219015 | 0.616745 | 5(Loss) | true |
