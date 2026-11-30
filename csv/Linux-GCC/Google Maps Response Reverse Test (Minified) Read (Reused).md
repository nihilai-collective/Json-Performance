
----
### Google Maps Response Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 890.706 | 0.0336438 | 2059.66ms | 11812 | 1280 | 23173.8 | 12647.1 | 0.0534732 | 5.78437 | 27.5916 | 5.55833 | 0.0141036 | 0.000125997 | 6.74632e-05 | 1(Win) | true |
| simdjson (ondemand) | 743.006 | 0.0473038 | 2293.41ms | 11812 | 80 | 4114.77 | 15161.1 | 0.0118739 | 6.82616 | 30.4003 | 5.91788 | 0.0135963 | 5.39705e-05 | 2.64561e-05 | 2(Loss) | true |
