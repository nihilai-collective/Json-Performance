
----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 20201.4 | 0.11078 | 16.0639ms | 2866 | 1280 | 28.7556 | 135.299 | 0.206566 | 0.098386 | 1(Win) | true |
| Glaze | 5712.38 | 0.0875466 | 50.6121ms | 2866 | 160 | 28.0748 | 478.475 | 0.00522466 | 0.410448 | 2(Loss) | true |
| simdjson (reflection) | 595.42 | 0.11903 | 469.396ms | 2866 | 40 | 1194.2 | 4590.43 | 0.380681 | 4.13425 | 3(Loss) | true |
