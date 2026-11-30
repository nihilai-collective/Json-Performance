
----
### Random Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1427.6 | 0.141609 | 6468.64ms | 676745 | 40 | 1.63937e+07 | 452082 | 0.0433251 | 3.55311 | 16.4049 | 3.2707 | 0.00673581 | 0.0125044 | 1.01959e-05 | 1(Win) | true |
| simdjson (ondemand) | 815.151 | 0.0667457 | 5342.62ms | 676745 | 320 | 8.93656e+07 | 791748 | 0.0156686 | 6.19842 | 29.1215 | 5.19959 | 0.0183448 | 0.0181281 | 7.01797e-05 | 2(Loss) | true |
