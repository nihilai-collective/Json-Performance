
----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 33477.4 | 0.0778214 | 28.7691ms | 9255 | 640 | 26.9419 | 263.648 | 0.0479812 | 0.0666699 | 1(Win) | true |
| Glaze | 4739.09 | 0.0600675 | 187.36ms | 9255 | 80 | 100.123 | 1862.44 | 0.0623793 | 0.515065 | 2(Loss) | true |
| simdjson (reflection) | 584.59 | 0.353766 | 1547.71ms | 9255 | 160 | 456458 | 15098.2 | 0.00935455 | 4.22793 | 3(Loss) | true |
