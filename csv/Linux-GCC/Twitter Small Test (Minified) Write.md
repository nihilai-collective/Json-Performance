
----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10349 | 0.0667998 | 29.8752ms | 2963 | 1280 | 42.5821 | 273.045 | 0.071766 | 0.215544 | 1(Win) | true |
| simdjson (reflection) | 9259.02 | 0.141211 | 33.1851ms | 2963 | 320 | 59.4318 | 305.188 | 0.0818498 | 0.243952 | 2(Loss) | true |
| Glaze | 5398.84 | 0.130532 | 54.9682ms | 2963 | 1280 | 597.458 | 523.397 | 0.254697 | 0.435376 | 3(Loss) | true |
