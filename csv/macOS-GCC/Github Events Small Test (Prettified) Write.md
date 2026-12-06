
----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14857.4 | 3.02014 | 21.0199ms | 2866 | 4890 | 150949 | 183.964 | 1.20085 | 1(Win) | true |
| Glaze | 3009.51 | 0.493211 | 94.582ms | 2866 | 4890 | 98115 | 908.198 | 2.08108 | 2(Loss) | true |
| simdjson (reflection) | 396.722 | 0.114718 | 694.585ms | 2866 | 4890 | 305460 | 6889.54 | 0.0820701 | 3(Loss) | true |
