@protocol DeviceCollectionDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[DeviceCollectionDelegate deviceAttached:];
-[DeviceCollectionDelegate deviceDetached:];
-[DeviceCollectionDelegate allDevicesDetached];
-[DeviceCollectionDelegate deviceChanged:];
-[DeviceCollectionDelegate nameChangedForDevice:];
-[DeviceCollectionDelegate startedOperationForDevice:allowCancel:];
-[DeviceCollectionDelegate startedOperationForDevice:withProgress:allowCancel:];
-[DeviceCollectionDelegate completedOperationForDevice:];

@end

@protocol FPItemCollectionItemIDBasedDelegate <FPItemCollectionMinimalDelegate>

@required

/* required instance methods */
-[FPItemCollectionItemIDBasedDelegate collection:didUpdateItems:replaceItemsByFormerID:deleteItemsWithIDs:];

@optional

@end

@protocol FPItemCollectionMinimalDelegate <NSObject>

@required

/* required instance methods */
-[FPItemCollectionMinimalDelegate dataForCollectionShouldBeReloaded:];

@optional

/* optional instance methods */
-[FPItemCollectionMinimalDelegate collection:didEncounterError:];
-[FPItemCollectionMinimalDelegate collection:didUpdateObservedItem:];
-[FPItemCollectionMinimalDelegate collectionDidFinishGathering:];

@end

@protocol NSCopying

@required

/* required instance methods */
-[NSCopying copyWithZone:];

@optional

@end

@protocol NSMutableCopying

@required

/* required instance methods */
-[NSMutableCopying mutableCopyWithZone:];

@optional

@end

@protocol NSObject

@required

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* required instance methods */
-[NSObject isEqual:];
-[NSObject class];
-[NSObject self];
-[NSObject performSelector:];
-[NSObject performSelector:withObject:];
-[NSObject performSelector:withObject:withObject:];
-[NSObject isProxy];
-[NSObject isKindOfClass:];
-[NSObject isMemberOfClass:];
-[NSObject conformsToProtocol:];
-[NSObject respondsToSelector:];
-[NSObject retain];
-[NSObject release];
-[NSObject autorelease];
-[NSObject retainCount];
-[NSObject zone];
-[NSObject hash];
-[NSObject superclass];
-[NSObject description];

@optional

/* optional instance methods */
-[NSObject debugDescription];

@end

@interface DSFPItemCollectionObserver : NSObject <FPItemCollectionItemIDBasedDelegate> {
    /* instance variables */
    {TNodePtr="fCountedNode"^{TNode}} fParentNode;
    {TNSRef<FPItemCollection, void>="fRef"@"FPItemCollection"} _collection;
    {TNSRef<NSArray<FPItem *>, void>="fRef"@"NSArray"} _FPItems;
    {TNSRef<NSError, void>="fRef"@"NSError"} _FPError;
    {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} _mutex;
    {TConditionVariable="fCondition"{condition_variable_any="__cv_"{condition_variable="__cv_"{_opaque_pthread_cond_t="__sig"q"__opaque"[40c]}}"__mut_"{shared_ptr<std::__1::mutex>="__ptr_"^{mutex}"__cntrl_"^{__shared_weak_count}}}"fWaitCount"i} _cv;
    i _useCount;
    B populated;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[DSFPItemCollectionObserver startObserving:withQueue:];
-[DSFPItemCollectionObserver stopObserving];
-[DSFPItemCollectionObserver fpItems];
-[DSFPItemCollectionObserver fpError];
-[DSFPItemCollectionObserver populated];
-[DSFPItemCollectionObserver collectionSynched];
-[DSFPItemCollectionObserver blockUntilPopulated];
-[DSFPItemCollectionObserver decrementUseCount];
-[DSFPItemCollectionObserver incrementUseCount];
-[DSFPItemCollectionObserver setFPItems:];
-[DSFPItemCollectionObserver dataForCollectionShouldBeReloaded:];
-[DSFPItemCollectionObserver collectionDidFinishGathering:];
-[DSFPItemCollectionObserver collection:didEncounterError:];
-[DSFPItemCollectionObserver collection:didUpdateObservedItem:];
-[DSFPItemCollectionObserver collection:didUpdateItems:replaceItemsByFormerID:deleteItemsWithIDs:];

@end

@interface DSFPItemStatusObserver : NSObject <FPItemCollectionItemIDBasedDelegate> {
    /* instance variables */
    {TNodePtr="fCountedNode"^{TNode}} fParentNode;
    {TNSRef<FPItemCollection, void>="fRef"@"FPItemCollection"} _collection;
    {TNSRef<NSError, void>="fRef"@"NSError"} _FPError;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[DSFPItemStatusObserver startObserving:withQueue:];
-[DSFPItemStatusObserver stopObserving];
-[DSFPItemStatusObserver updateFPItems:];
-[DSFPItemStatusObserver dataForCollectionShouldBeReloaded:];
-[DSFPItemStatusObserver updateNodesFPItemsFromCollection:];
-[DSFPItemStatusObserver collection:didUpdateItems:replaceItemsByFormerID:deleteItemsWithIDs:];
-[DSFPItemStatusObserver collection:didEncounterError:];
-[DSFPItemStatusObserver fpError];

@end

@interface DSFileProgress : NSObject {
    /* instance variables */
    {vector<TKeyValueObserver, std::__1::allocator<TKeyValueObserver> >="__begin_"^{TKeyValueObserver}"__end_"^{TKeyValueObserver}"__end_cap_"{__compressed_pair<TKeyValueObserver *, std::__1::allocator<TKeyValueObserver> >="__value_"^{TKeyValueObserver}}} _observers;
}

/* instance methods */
-[DSFileProgress startObserving:];
-[DSFileProgress stopObserving];
-[DSFileProgress progressChanged:];

@end

@interface DSFileUbiquityObserver : NSObject {
    /* instance variables */
    {TNSRef<NSMetadataQuery, void>="fRef"@"NSMetadataQuery"} _query;
    {TNodePtr="fCountedNode"^{TNode}} fParentNode;
    B fSelfObserving;
    {TKeyValueObserver="fObserver"{TNSRef<DS_TKeyValueObserverGlue, void>="fRef"@"DS_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _resultsObserver;
}

/* instance methods */
-[DSFileUbiquityObserver startObserving:];
-[DSFileUbiquityObserver stopObserving];
-[DSFileUbiquityObserver updateNodesFromResults];
-[DSFileUbiquityObserver updateNodes:];
-[DSFileUbiquityObserver resultsChanged:kind:];

@end

@interface DSITunesObserver : NSObject <DeviceCollectionDelegate> {
    /* instance variables */
    {TNodePtr="fCountedNode"^{TNode}} fParentNode;
    {TNSRef<NSMutableArray<AMPDevice *>, void>="fRef"@"NSMutableArray"} fDevices;
    {TNSRef<DeviceCollection, void>="fRef"@"DeviceCollection"} fCollection;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[DSITunesObserver startObserving];
-[DSITunesObserver stopObserving];
-[DSITunesObserver iTuneDevices];
-[DSITunesObserver copyCollection];
-[DSITunesObserver syncDeviceList];
-[DSITunesObserver deviceAttached:];
-[DSITunesObserver nameChangedForDevice:];
-[DSITunesObserver deviceDetached:];
-[DSITunesObserver deviceChanged:];
-[DSITunesObserver allDevicesDetached];
-[DSITunesObserver startedOperationForDevice:withProgress:allowCancel:];
-[DSITunesObserver startedOperationForDevice:allowCancel:];
-[DSITunesObserver completedOperationForDevice:];

@end

@interface DSProvidersObserver : NSObject {
    /* instance variables */
    {TNodePtr="fCountedNode"^{TNode}} fParentNode;
    {TNSRef<NSObject, void>="fRef"@"NSObject"} _token;
    {TNSRef<NSArray<FPProviderDomain *>, void>="fRef"@"NSArray"} _providers;
}

/* instance methods */
-[DSProvidersObserver startObserving];
-[DSProvidersObserver stopObserving];
-[DSProvidersObserver providers];
-[DSProvidersObserver setProviders:];

@end

@interface DS_TDSHelperConnectionHandler : NSObject {
    /* instance variables */
    ^{TDSHelperContext=^^?{mutex={_opaque_pthread_mutex_t=q[56c]}}{TConditionVariable={condition_variable_any={condition_variable={_opaque_pthread_cond_t=q[40c]}}{shared_ptr<std::__1::mutex>=^{mutex}^{__shared_weak_count}}}i}BI{TRef<NSObject<OS_xpc_object> *, TRetainReleasePolicy<xpc_object_t> >=@}{TString={TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >=^{__CFString}}}[16C]^{AuthorizationOpaqueRef}{TRef<NSObject<OS_xpc_object> *, TRetainReleasePolicy<xpc_object_t> >=@}{TNSRef<DS_TDSHelperConnectionHandler, void>=@}} _helper;
    {TDSMutex="fMutex"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} _mutex;
}

/* instance methods */
-[DS_TDSHelperConnectionHandler initWithHelper:];
-[DS_TDSHelperConnectionHandler handleHelperEvent:];
-[DS_TDSHelperConnectionHandler clearHelper];

@end

@interface DS_TFPItemProgressObserver : NSObject {
    /* instance variables */
    {TNodePtr="fCountedNode"^{TNode}} _node;
    {TNSRef<NSProgress, void>="fRef"@"NSProgress"} _progress;
    {vector<TKeyValueObserver, std::__1::allocator<TKeyValueObserver> >="__begin_"^{TKeyValueObserver}"__end_"^{TKeyValueObserver}"__end_cap_"{__compressed_pair<TKeyValueObserver *, std::__1::allocator<TKeyValueObserver> >="__value_"^{TKeyValueObserver}}} _observers;
}

/* instance methods */
-[DS_TFPItemProgressObserver initWithNode:forProgress:];

@end

@interface DS_TKeyValueObserverGlue : NSObject {
    /* instance variables */
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _functor;
    {function<void (NSDictionary<NSString *,NSObject *> *)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void (NSDictionary<NSString *,NSObject *> *)>}} _functorWithChange;
    {unordered_set<NSObject *, std::__1::hash<NSObject *>, std::__1::equal_to<NSObject *>, std::__1::allocator<NSObject *> >="__table_"{__hash_table<NSObject *, std::__1::hash<NSObject *>, std::__1::equal_to<NSObject *>, std::__1::allocator<NSObject *> >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<NSObject *, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<NSObject *, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<NSObject *, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<NSObject *, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<NSObject *, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<NSObject *, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<NSObject *, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<NSObject *, void *> *>, std::__1::allocator<std::__1::__hash_node<NSObject *, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<NSObject *, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<NSObject *, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::hash<NSObject *> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::equal_to<NSObject *> >="__value_"f}}} _observedObjects;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _observedKeyPath;
}

/* instance methods */
-[DS_TKeyValueObserverGlue initWithFunctor:observedObjects:observedKeyPath:];
-[DS_TKeyValueObserverGlue initWithFunctorWithChange:observedObjects:observedKeyPath:];
-[DS_TKeyValueObserverGlue initCommon:observedKeyPath:];
-[DS_TKeyValueObserverGlue observeValueForKeyPath:ofObject:change:context:];

@end

@interface DSiTunesProgress : NSObject {
    /* instance variables */
    {TNSRef<NSProgress, void>="fRef"@"NSProgress"} _progress;
    {TNSRef<AMPDevice, void>="fRef"@"AMPDevice"} _device;
    {TNodePtr="fCountedNode"^{TNode}} _deviceNode;
    {vector<TKeyValueObserver, std::__1::allocator<TKeyValueObserver> >="__begin_"^{TKeyValueObserver}"__end_"^{TKeyValueObserver}"__end_cap_"{__compressed_pair<TKeyValueObserver *, std::__1::allocator<TKeyValueObserver> >="__value_"^{TKeyValueObserver}}} _observers;
}

/* class methods */
+[DSiTunesProgress nodeForDevice:];

/* instance methods */
-[DSiTunesProgress initWithDevice:andProgress:];
-[DSiTunesProgress aboutToTearDown];
-[DSiTunesProgress progress];
-[DSiTunesProgress sendUpdate];

@end

@interface FINode : NSObject <NSCopying>

/* class methods */
+[FINode nodeFromNodeRef:];

/* instance methods */
-[FINode nodeRef];
-[FINode asTNode];
-[FINode mutableCopy];
-[FINode copyWithZone:];
-[FINode original];

@end

@interface FIReplicaNode : FINode {
    /* instance variables */
    {TNSRef<FITNode, void>="fRef"@"FITNode"} _node;
}

/* instance methods */
-[FIReplicaNode init:];
-[FIReplicaNode dealloc];
-[FIReplicaNode asTNode];
-[FIReplicaNode description];
-[FIReplicaNode original];

@end

@interface FITNode : FINode {
    /* instance variables */
    [15^v] _node;
}

/* instance methods */
-[FITNode deleteTNode];
-[FITNode dealloc];
-[FITNode asTNodeObject];
-[FITNode asTNode];
-[FITNode releaseUnderMonitor];
-[FITNode description];

@end

