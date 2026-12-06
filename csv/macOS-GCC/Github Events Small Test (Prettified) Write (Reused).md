
----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16973 | 3.29155 | 18.5421ms | 2866 | 4890 | 137387 | 161.034 | 1.85575 | 1(Win) | true |
| Glaze | 3357.71 | 0.721209 | 83.4258ms | 2866 | 4890 | 168538 | 814.017 | 0.669945 | 2(Loss) | true |
| simdjson (reflection) | 399.642 | 0.327015 | 693.305ms | 2866 | 320 | 160064 | 6839.2 | 0.19925 | 3(Loss) | true |
