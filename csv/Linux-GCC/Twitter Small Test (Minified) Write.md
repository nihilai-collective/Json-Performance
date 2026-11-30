
----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11388.9 | 0.226955 | 27.6338ms | 2963 | 80 | 25.3669 | 248.113 | 0.19687 | 0.19444 | 1(Win) | true |
| simdjson (reflection) | 8707.97 | 0.344541 | 37.4311ms | 2963 | 40 | 50 | 324.5 | 0.102617 | 0.260133 | 2(Loss) | true |
| Glaze | 5090.3 | 0.119783 | 58.6779ms | 2963 | 320 | 141.487 | 555.122 | 0.0715445 | 0.463005 | 3(Loss) | true |
