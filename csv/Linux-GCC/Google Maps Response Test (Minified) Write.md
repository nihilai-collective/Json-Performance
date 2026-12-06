
----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15842.1 | 0.0720113 | 74.5475ms | 11812 | 160 | 41.9512 | 711.069 | 0.120563 | 0.150342 | 1(Win) | true |
| simdjson (reflection) | 11937.2 | 0.0636669 | 97.7342ms | 11812 | 160 | 57.7553 | 943.675 | 0.0661866 | 0.201898 | 2(Loss) | true |
| Glaze | 3785.09 | 0.0867627 | 302.935ms | 11812 | 30 | 200.024 | 2976.1 | 0.0805775 | 0.648372 | 3(Loss) | true |
