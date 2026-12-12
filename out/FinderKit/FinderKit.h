@protocol BrowserContainerDelegate

@required

/* required instance methods */
-[BrowserContainerDelegate containerWindowState:];
-[BrowserContainerDelegate containerInBrowseMode:];
-[BrowserContainerDelegate containerSelectionChanged:];
-[BrowserContainerDelegate containerContentChanged:];
-[BrowserContainerDelegate containerWindowDidChange:];
-[BrowserContainerDelegate containerCloseContainer:];
-[BrowserContainerDelegate containerConnectBackupDelegate:];
-[BrowserContainerDelegate containerValidateToolbarItem:];
-[BrowserContainerDelegate shouldShowRecents];
-[BrowserContainerDelegate browserViewContainerControllerForContainer:];

@optional

@end

@protocol BrowserContainerSearching

@required

/* required instance methods */
-[BrowserContainerSearching containerQuerySearchUTIs:];
-[BrowserContainerSearching toolbarSearchFieldIsVisible];
-[BrowserContainerSearching toolbarSearchField];
-[BrowserContainerSearching toolbarMakeSearchFieldFirstResponder];
-[BrowserContainerSearching toolbarHistorySearchTemplate];
-[BrowserContainerSearching searchDidBeginWithScopes:selectedScopeIndex:];
-[BrowserContainerSearching searchWasChanged];

@optional

@end

@protocol BrowserContainerTargeting

@required

/* required instance methods */
-[BrowserContainerTargeting containerViewStyleChanged:];
-[BrowserContainerTargeting containerTargetWillChange:];
-[BrowserContainerTargeting containerTargetDidChange:];
-[BrowserContainerTargeting containerHistoryDidChange:];
-[BrowserContainerTargeting container:adjustProposedTargetPath:];
-[BrowserContainerTargeting containerForgetSpringState:];

@optional

@end

@protocol CAAnimationDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[CAAnimationDelegate animationDidStart:];
-[CAAnimationDelegate animationDidStop:finished:];

@end

@protocol CALayerDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[CALayerDelegate displayLayer:];
-[CALayerDelegate drawLayer:inContext:];
-[CALayerDelegate layerWillDraw:];
-[CALayerDelegate layoutSublayersOfLayer:];
-[CALayerDelegate actionForLayer:forKey:];

@end

@protocol FIAliasResolution <NSObject>

@required

/* required instance methods */
-[FIAliasResolution alias:resolvedAs:temporaryNode:];

@optional

@end

@protocol FIFinderSyncExtensionHostProtocol <NSObject>

@required

/* required instance methods */
-[FIFinderSyncExtensionHostProtocol registerForDirectoryAtURL:];
-[FIFinderSyncExtensionHostProtocol unregisterForDirectoryAtURL:];
-[FIFinderSyncExtensionHostProtocol setToolbarItemName:imageData:isTemplate:toolTip:];
-[FIFinderSyncExtensionHostProtocol setBadgeImageDictionary:label:forIdentifier:];
-[FIFinderSyncExtensionHostProtocol setBadgeIdentifiersForURLs:];

@optional

@end

@protocol FIFinderSyncExtensionProtocol <NSObject>

@required

/* required instance methods */
-[FIFinderSyncExtensionProtocol begin];
-[FIFinderSyncExtensionProtocol cleanUp];
-[FIFinderSyncExtensionProtocol startWatchingDirectoryURL:];
-[FIFinderSyncExtensionProtocol stopWatchingDirectoryURL:];
-[FIFinderSyncExtensionProtocol requestBadgeIdentifierForURL:];
-[FIFinderSyncExtensionProtocol requestMenuItemsForTarget:selectedItems:menu:result:];
-[FIFinderSyncExtensionProtocol executeCommand:target:items:];
-[FIFinderSyncExtensionProtocol executeCommandWithMenuItemDictionary:target:items:];
-[FIFinderSyncExtensionProtocol supportedServiceNamesForItemWithURL:completionHandler:];
-[FIFinderSyncExtensionProtocol valuesForAttributes:forItemWithURL:completion:];

@optional

@end

@protocol FILocationPopUpDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[FILocationPopUpDelegate finderLocationPopUp:didChangeToDirectoryURL:];
-[FILocationPopUpDelegate finderLocationPopUpRequestRecentPlaces:];
-[FILocationPopUpDelegate finderLocationPopUpMenuOptions:];
-[FILocationPopUpDelegate finderLocationPopUpOtherLocation:];
-[FILocationPopUpDelegate finderLocationPopUpWillDisplay:];
-[FILocationPopUpDelegate finderLocationPopUpWantsSidebarMenuItem:];
-[FILocationPopUpDelegate finderLocationPopUpSidebarIsShowing:];
-[FILocationPopUpDelegate cmdToggleFinderKitSidebar:];

@end

@protocol FI_TAirDropNotAvailableDelegateProtocol <NSObject>

@required

/* required instance methods */
-[FI_TAirDropNotAvailableDelegateProtocol explanationText];
-[FI_TAirDropNotAvailableDelegateProtocol buttonTitle];
-[FI_TAirDropNotAvailableDelegateProtocol actionButtonPressed:];

@optional

@end

@protocol FPUIActionViewControllerDelegate <NSObject>

@required

/* required instance methods */
-[FPUIActionViewControllerDelegate actionControllerDidFinishAction:error:];

@optional

/* optional instance methods */
-[FPUIActionViewControllerDelegate actionControllerDidFinishAction:userInfo:error:];
-[FPUIActionViewControllerDelegate actionController:presentError:completion:];

@end

@protocol IAsyncNodeOperationDelegateProtocol <NSObject, TMarkTornDown>

@required

/* required instance methods */
-[IAsyncNodeOperationDelegateProtocol aboutToTearDown];

@optional

/* optional instance methods */
-[IAsyncNodeOperationDelegateProtocol asyncNodeOperation:statusNotification:];
-[IAsyncNodeOperationDelegateProtocol asyncNodeOperation:errorNotification:error:reply:];
-[IAsyncNodeOperationDelegateProtocol asyncNodeOperation:subOperationStarted:];
-[IAsyncNodeOperationDelegateProtocol asyncNodeOperation:subOperationCompleted:targetNode:];
-[IAsyncNodeOperationDelegateProtocol asyncNodeOperation:completedNotification:];

@end

@protocol ISpawnOriginDelegateProtocol <NSObject>

@required

/* required instance methods */
-[ISpawnOriginDelegateProtocol globalZoomRectForNode:];
-[ISpawnOriginDelegateProtocol zoomImageForNode:contentRect:];
-[ISpawnOriginDelegateProtocol window];

@optional

/* optional instance methods */
-[ISpawnOriginDelegateProtocol quickLookSharedPreviewView];

@end

@protocol NSAccessibilityElement <NSObject>

@required

/* required instance methods */
-[NSAccessibilityElement accessibilityFrame];
-[NSAccessibilityElement accessibilityParent];

@optional

/* optional instance methods */
-[NSAccessibilityElement isAccessibilityFocused];
-[NSAccessibilityElement accessibilityIdentifier];

@end

@protocol NSAccessibilityGroup <NSAccessibilityElement>

@required

@optional

@end

@protocol NSAccessibilityImage <NSAccessibilityElement>

@required

/* required instance methods */
-[NSAccessibilityImage accessibilityLabel];

@optional

@end

@protocol NSAccessibilityProgressIndicator <NSAccessibilityGroup>

@required

/* required instance methods */
-[NSAccessibilityProgressIndicator accessibilityValue];

@optional

@end

@protocol NSBrowserDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[NSBrowserDelegate browser:numberOfRowsInColumn:];
-[NSBrowserDelegate browser:createRowsForColumn:inMatrix:];
-[NSBrowserDelegate browser:numberOfChildrenOfItem:];
-[NSBrowserDelegate browser:child:ofItem:];
-[NSBrowserDelegate browser:isLeafItem:];
-[NSBrowserDelegate browser:objectValueForItem:];
-[NSBrowserDelegate browser:heightOfRow:inColumn:];
-[NSBrowserDelegate rootItemForBrowser:];
-[NSBrowserDelegate browser:setObjectValue:forItem:];
-[NSBrowserDelegate browser:shouldEditItem:];
-[NSBrowserDelegate browser:willDisplayCell:atRow:column:];
-[NSBrowserDelegate browser:titleOfColumn:];
-[NSBrowserDelegate browser:selectCellWithString:inColumn:];
-[NSBrowserDelegate browser:selectRow:inColumn:];
-[NSBrowserDelegate browser:isColumnValid:];
-[NSBrowserDelegate browserWillScroll:];
-[NSBrowserDelegate browserDidScroll:];
-[NSBrowserDelegate browser:shouldSizeColumn:forUserResize:toWidth:];
-[NSBrowserDelegate browser:sizeToFitWidthOfColumn:];
-[NSBrowserDelegate browserColumnConfigurationDidChange:];
-[NSBrowserDelegate browser:shouldShowCellExpansionForRow:column:];
-[NSBrowserDelegate browser:writeRowsWithIndexes:inColumn:toPasteboard:];
-[NSBrowserDelegate browser:namesOfPromisedFilesDroppedAtDestination:forDraggedRowsWithIndexes:inColumn:];
-[NSBrowserDelegate browser:canDragRowsWithIndexes:inColumn:withEvent:];
-[NSBrowserDelegate browser:draggingImageForRowsWithIndexes:inColumn:withEvent:offset:];
-[NSBrowserDelegate browser:validateDrop:proposedRow:column:dropOperation:];
-[NSBrowserDelegate browser:acceptDrop:atRow:column:dropOperation:];
-[NSBrowserDelegate browser:typeSelectStringForRow:inColumn:];
-[NSBrowserDelegate browser:shouldTypeSelectForEvent:withCurrentSearchString:];
-[NSBrowserDelegate browser:nextTypeSelectMatchFromRow:toRow:inColumn:forString:];
-[NSBrowserDelegate browser:previewViewControllerForLeafItem:];
-[NSBrowserDelegate browser:headerViewControllerForItem:];
-[NSBrowserDelegate browser:didChangeLastColumn:toColumn:];
-[NSBrowserDelegate browser:selectionIndexesForProposedSelection:inColumn:];

@end

@protocol NSCollectionViewDataSource <NSObject>

@required

/* required instance methods */
-[NSCollectionViewDataSource collectionView:numberOfItemsInSection:];
-[NSCollectionViewDataSource collectionView:itemForRepresentedObjectAtIndexPath:];

@optional

/* optional instance methods */
-[NSCollectionViewDataSource numberOfSectionsInCollectionView:];
-[NSCollectionViewDataSource collectionView:viewForSupplementaryElementOfKind:atIndexPath:];

@end

@protocol NSCollectionViewDataSourcePrivate <NSCollectionViewDataSource>

@required

@optional

/* optional instance methods */
-[NSCollectionViewDataSourcePrivate rubberbandViewForCollectionView:];
-[NSCollectionViewDataSourcePrivate collectionView:numberOfChildrenOfRepresentedObject:];
-[NSCollectionViewDataSourcePrivate collectionView:child:ofRepresentedObject:];
-[NSCollectionViewDataSourcePrivate collectionView:itemForRepresentedObject:atIndexPath:];

@end

@protocol NSCollectionViewDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[NSCollectionViewDelegate collectionView:canDragItemsAtIndexPaths:withEvent:];
-[NSCollectionViewDelegate collectionView:canDragItemsAtIndexes:withEvent:];
-[NSCollectionViewDelegate collectionView:writeItemsAtIndexPaths:toPasteboard:];
-[NSCollectionViewDelegate collectionView:writeItemsAtIndexes:toPasteboard:];
-[NSCollectionViewDelegate collectionView:namesOfPromisedFilesDroppedAtDestination:forDraggedItemsAtIndexPaths:];
-[NSCollectionViewDelegate collectionView:namesOfPromisedFilesDroppedAtDestination:forDraggedItemsAtIndexes:];
-[NSCollectionViewDelegate collectionView:draggingImageForItemsAtIndexPaths:withEvent:offset:];
-[NSCollectionViewDelegate collectionView:draggingImageForItemsAtIndexes:withEvent:offset:];
-[NSCollectionViewDelegate collectionView:validateDrop:proposedIndexPath:dropOperation:];
-[NSCollectionViewDelegate collectionView:validateDrop:proposedIndex:dropOperation:];
-[NSCollectionViewDelegate collectionView:acceptDrop:indexPath:dropOperation:];
-[NSCollectionViewDelegate collectionView:acceptDrop:index:dropOperation:];
-[NSCollectionViewDelegate collectionView:pasteboardWriterForItemAtIndexPath:];
-[NSCollectionViewDelegate collectionView:pasteboardWriterForItemAtIndex:];
-[NSCollectionViewDelegate collectionView:draggingSession:willBeginAtPoint:forItemsAtIndexPaths:];
-[NSCollectionViewDelegate collectionView:draggingSession:willBeginAtPoint:forItemsAtIndexes:];
-[NSCollectionViewDelegate collectionView:draggingSession:endedAtPoint:dragOperation:];
-[NSCollectionViewDelegate collectionView:updateDraggingItemsForDrag:];
-[NSCollectionViewDelegate collectionView:shouldChangeItemsAtIndexPaths:toHighlightState:];
-[NSCollectionViewDelegate collectionView:didChangeItemsAtIndexPaths:toHighlightState:];
-[NSCollectionViewDelegate collectionView:shouldSelectItemsAtIndexPaths:];
-[NSCollectionViewDelegate collectionView:shouldDeselectItemsAtIndexPaths:];
-[NSCollectionViewDelegate collectionView:didSelectItemsAtIndexPaths:];
-[NSCollectionViewDelegate collectionView:didDeselectItemsAtIndexPaths:];
-[NSCollectionViewDelegate collectionView:willDisplayItem:forRepresentedObjectAtIndexPath:];
-[NSCollectionViewDelegate collectionView:willDisplaySupplementaryView:forElementKind:atIndexPath:];
-[NSCollectionViewDelegate collectionView:didEndDisplayingItem:forRepresentedObjectAtIndexPath:];
-[NSCollectionViewDelegate collectionView:didEndDisplayingSupplementaryView:forElementOfKind:atIndexPath:];
-[NSCollectionViewDelegate collectionView:transitionLayoutForOldLayout:newLayout:];

@end

@protocol NSCollectionViewElement <NSObject, NSUserInterfaceItemIdentification>

@required

@optional

/* optional instance methods */
-[NSCollectionViewElement prepareForReuse];
-[NSCollectionViewElement applyLayoutAttributes:];
-[NSCollectionViewElement willTransitionFromLayout:toLayout:];
-[NSCollectionViewElement didTransitionFromLayout:toLayout:];
-[NSCollectionViewElement preferredLayoutAttributesFittingAttributes:];

@end

@protocol NSCollectionViewReusable <NSCollectionViewElement>

@required

@property (T@"NSString",R) reuseIdentifier;

/* required instance methods */
-[NSCollectionViewReusable reuseIdentifier];

@optional

@end

@protocol NSCollectionViewSectionHeaderView <NSCollectionViewElement>

@required

@property (T@"NSButton",W) sectionCollapseButton;

@optional

/* optional instance methods */
-[NSCollectionViewSectionHeaderView sectionCollapseButton];
-[NSCollectionViewSectionHeaderView setSectionCollapseButton:];

@end

@protocol NSCollectionViewSectionHeaderViewPrivate <NSCollectionViewSectionHeaderView>

@required

@property (Tc,GisFloating) floating;

@optional

/* optional instance methods */
-[NSCollectionViewSectionHeaderViewPrivate isFloating];
-[NSCollectionViewSectionHeaderViewPrivate setFloating:];

@end

@protocol NSComboBoxDataSource <NSObject>

@required

@optional

/* optional instance methods */
-[NSComboBoxDataSource numberOfItemsInComboBox:];
-[NSComboBoxDataSource comboBox:objectValueForItemAtIndex:];
-[NSComboBoxDataSource comboBox:indexOfItemWithStringValue:];
-[NSComboBoxDataSource comboBox:completedString:];

@end

@protocol NSComboBoxDelegate <NSTextFieldDelegate>

@required

@optional

/* optional instance methods */
-[NSComboBoxDelegate comboBoxWillPopUp:];
-[NSComboBoxDelegate comboBoxWillDismiss:];
-[NSComboBoxDelegate comboBoxSelectionDidChange:];
-[NSComboBoxDelegate comboBoxSelectionIsChanging:];

@end

@protocol NSControlTextEditingDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[NSControlTextEditingDelegate controlTextDidBeginEditing:];
-[NSControlTextEditingDelegate controlTextDidEndEditing:];
-[NSControlTextEditingDelegate controlTextDidChange:];
-[NSControlTextEditingDelegate control:textShouldBeginEditing:];
-[NSControlTextEditingDelegate control:textShouldEndEditing:];
-[NSControlTextEditingDelegate control:didFailToFormatString:errorDescription:];
-[NSControlTextEditingDelegate control:didFailToValidatePartialString:errorDescription:];
-[NSControlTextEditingDelegate control:isValidObject:];
-[NSControlTextEditingDelegate control:textView:doCommandBySelector:];
-[NSControlTextEditingDelegate control:textView:completions:forPartialWordRange:indexOfSelectedItem:];

@end

@protocol NSCopying

@required

/* required instance methods */
-[NSCopying copyWithZone:];

@optional

@end

@protocol NSDraggingDestination <NSObject>

@required

@optional

/* optional instance methods */
-[NSDraggingDestination draggingEntered:];
-[NSDraggingDestination draggingUpdated:];
-[NSDraggingDestination draggingExited:];
-[NSDraggingDestination prepareForDragOperation:];
-[NSDraggingDestination performDragOperation:];
-[NSDraggingDestination concludeDragOperation:];
-[NSDraggingDestination draggingEnded:];
-[NSDraggingDestination wantsPeriodicDraggingUpdates];
-[NSDraggingDestination updateDraggingItemsForDrag:];

@end

@protocol NSDraggingSource <NSObject>

@required

/* required instance methods */
-[NSDraggingSource draggingSession:sourceOperationMaskForDraggingContext:];

@optional

/* optional instance methods */
-[NSDraggingSource draggingSession:willBeginAtPoint:];
-[NSDraggingSource draggingSession:movedToPoint:];
-[NSDraggingSource draggingSession:endedAtPoint:operation:];
-[NSDraggingSource ignoreModifierKeysForDraggingSession:];

@end

@protocol NSGestureRecognizerDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[NSGestureRecognizerDelegate gestureRecognizer:shouldAttemptToRecognizeWithEvent:];
-[NSGestureRecognizerDelegate gestureRecognizerShouldBegin:];
-[NSGestureRecognizerDelegate gestureRecognizer:shouldRecognizeSimultaneouslyWithGestureRecognizer:];
-[NSGestureRecognizerDelegate gestureRecognizer:shouldRequireFailureOfGestureRecognizer:];
-[NSGestureRecognizerDelegate gestureRecognizer:shouldBeRequiredToFailByGestureRecognizer:];
-[NSGestureRecognizerDelegate gestureRecognizer:shouldReceiveTouch:];

@end

@protocol NSGestureRecognizerDelegatePrivate <NSGestureRecognizerDelegate>

@required

@optional

/* optional instance methods */
-[NSGestureRecognizerDelegatePrivate _gestureRecognizer:shouldRequireFailureOfGestureRecognizer:];
-[NSGestureRecognizerDelegatePrivate _gestureRecognizer:shouldBeRequiredToFailByGestureRecognizer:];
-[NSGestureRecognizerDelegatePrivate _gestureRecognizerShouldBegin:];
-[NSGestureRecognizerDelegatePrivate _gestureRecognizer:shouldRecognizeSimultaneouslyWithGestureRecognizer:];
-[NSGestureRecognizerDelegatePrivate _gestureRecognizer:canPreventGestureRecognizer:];
-[NSGestureRecognizerDelegatePrivate _gestureRecognizer:canBePreventedByGestureRecognizer:];
-[NSGestureRecognizerDelegatePrivate _gestureRecognizer:shouldAttemptToRecognizeWithEvent:];
-[NSGestureRecognizerDelegatePrivate _gestureRecognizer:shouldSendActionWhenPossibleConcurrentlyWithRecognizer:];
-[NSGestureRecognizerDelegatePrivate _gestureRecognizer:shouldReceiveTouch:];

@end

@protocol NSImmediateActionAnimationController <NSObject>

@required

@optional

/* optional instance methods */
-[NSImmediateActionAnimationController recognizerWillBeginAnimation:];
-[NSImmediateActionAnimationController recognizerDidUpdateAnimation:];
-[NSImmediateActionAnimationController recognizerDidCancelAnimation:];
-[NSImmediateActionAnimationController recognizerDidCompleteAnimation:];
-[NSImmediateActionAnimationController recognizerDidDismissAnimation:];

@end

@protocol NSImmediateActionGestureRecognizerDelegate <NSGestureRecognizerDelegate>

@required

@optional

/* optional instance methods */
-[NSImmediateActionGestureRecognizerDelegate immediateActionRecognizerWillPrepare:];
-[NSImmediateActionGestureRecognizerDelegate immediateActionRecognizerWillBeginAnimation:];
-[NSImmediateActionGestureRecognizerDelegate immediateActionRecognizerDidUpdateAnimation:];
-[NSImmediateActionGestureRecognizerDelegate immediateActionRecognizerDidCancelAnimation:];
-[NSImmediateActionGestureRecognizerDelegate immediateActionRecognizerDidCompleteAnimation:];

@end

@protocol NSMenuDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[NSMenuDelegate menuNeedsUpdate:];
-[NSMenuDelegate numberOfItemsInMenu:];
-[NSMenuDelegate menu:updateItem:atIndex:shouldCancel:];
-[NSMenuDelegate menuHasKeyEquivalent:forEvent:target:action:];
-[NSMenuDelegate menuWillOpen:];
-[NSMenuDelegate menuDidClose:];
-[NSMenuDelegate menu:willHighlightItem:];
-[NSMenuDelegate confinementRectForMenu:onScreen:];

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

@protocol NSOutlineViewDataSource <NSObject>

@required

@optional

/* optional instance methods */
-[NSOutlineViewDataSource outlineView:numberOfChildrenOfItem:];
-[NSOutlineViewDataSource outlineView:child:ofItem:];
-[NSOutlineViewDataSource outlineView:isItemExpandable:];
-[NSOutlineViewDataSource outlineView:objectValueForTableColumn:byItem:];
-[NSOutlineViewDataSource outlineView:setObjectValue:forTableColumn:byItem:];
-[NSOutlineViewDataSource outlineView:itemForPersistentObject:];
-[NSOutlineViewDataSource outlineView:persistentObjectForItem:];
-[NSOutlineViewDataSource outlineView:sortDescriptorsDidChange:];
-[NSOutlineViewDataSource outlineView:pasteboardWriterForItem:];
-[NSOutlineViewDataSource outlineView:draggingSession:willBeginAtPoint:forItems:];
-[NSOutlineViewDataSource outlineView:draggingSession:endedAtPoint:operation:];
-[NSOutlineViewDataSource outlineView:writeItems:toPasteboard:];
-[NSOutlineViewDataSource outlineView:updateDraggingItemsForDrag:];
-[NSOutlineViewDataSource outlineView:validateDrop:proposedItem:proposedChildIndex:];
-[NSOutlineViewDataSource outlineView:acceptDrop:item:childIndex:];
-[NSOutlineViewDataSource outlineView:namesOfPromisedFilesDroppedAtDestination:forDraggedItems:];

@end

@protocol NSOutlineViewDelegate <NSControlTextEditingDelegate>

@required

@optional

/* optional instance methods */
-[NSOutlineViewDelegate outlineView:viewForTableColumn:item:];
-[NSOutlineViewDelegate outlineView:rowViewForItem:];
-[NSOutlineViewDelegate outlineView:didAddRowView:forRow:];
-[NSOutlineViewDelegate outlineView:didRemoveRowView:forRow:];
-[NSOutlineViewDelegate outlineView:willDisplayCell:forTableColumn:item:];
-[NSOutlineViewDelegate outlineView:shouldEditTableColumn:item:];
-[NSOutlineViewDelegate selectionShouldChangeInOutlineView:];
-[NSOutlineViewDelegate outlineView:shouldSelectItem:];
-[NSOutlineViewDelegate outlineView:selectionIndexesForProposedSelection:];
-[NSOutlineViewDelegate outlineView:shouldSelectTableColumn:];
-[NSOutlineViewDelegate outlineView:mouseDownInHeaderOfTableColumn:];
-[NSOutlineViewDelegate outlineView:didClickTableColumn:];
-[NSOutlineViewDelegate outlineView:didDragTableColumn:];
-[NSOutlineViewDelegate outlineView:toolTipForCell:rect:tableColumn:item:mouseLocation:];
-[NSOutlineViewDelegate outlineView:heightOfRowByItem:];
-[NSOutlineViewDelegate outlineView:typeSelectStringForTableColumn:item:];
-[NSOutlineViewDelegate outlineView:nextTypeSelectMatchFromItem:toItem:forString:];
-[NSOutlineViewDelegate outlineView:shouldTypeSelectForEvent:withCurrentSearchString:];
-[NSOutlineViewDelegate outlineView:shouldShowCellExpansionForTableColumn:item:];
-[NSOutlineViewDelegate outlineView:shouldTrackCell:forTableColumn:item:];
-[NSOutlineViewDelegate outlineView:dataCellForTableColumn:item:];
-[NSOutlineViewDelegate outlineView:isGroupItem:];
-[NSOutlineViewDelegate outlineView:shouldExpandItem:];
-[NSOutlineViewDelegate outlineView:shouldCollapseItem:];
-[NSOutlineViewDelegate outlineView:willDisplayOutlineCell:forTableColumn:item:];
-[NSOutlineViewDelegate outlineView:sizeToFitWidthOfColumn:];
-[NSOutlineViewDelegate outlineView:shouldReorderColumn:toColumn:];
-[NSOutlineViewDelegate outlineView:shouldShowOutlineCellForItem:];
-[NSOutlineViewDelegate outlineViewSelectionDidChange:];
-[NSOutlineViewDelegate outlineViewColumnDidMove:];
-[NSOutlineViewDelegate outlineViewColumnDidResize:];
-[NSOutlineViewDelegate outlineViewSelectionIsChanging:];
-[NSOutlineViewDelegate outlineViewItemWillExpand:];
-[NSOutlineViewDelegate outlineViewItemDidExpand:];
-[NSOutlineViewDelegate outlineViewItemWillCollapse:];
-[NSOutlineViewDelegate outlineViewItemDidCollapse:];

@end

@protocol NSPasteboardReading <NSObject>

@required

/* class methods */
+[NSPasteboardReading readableTypesForPasteboard:];

@optional

/* optional instance methods */
-[NSPasteboardReading initWithPasteboardPropertyList:ofType:];

@end

@protocol NSPasteboardWriting <NSObject>

@required

/* required instance methods */
-[NSPasteboardWriting writableTypesForPasteboard:];
-[NSPasteboardWriting pasteboardPropertyListForType:];

@optional

/* optional instance methods */
-[NSPasteboardWriting writingOptionsForType:pasteboard:];

@end

@protocol NSPathControlDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[NSPathControlDelegate pathControl:shouldDragItem:withPasteboard:];
-[NSPathControlDelegate pathControl:shouldDragPathComponentCell:withPasteboard:];
-[NSPathControlDelegate pathControl:validateDrop:];
-[NSPathControlDelegate pathControl:acceptDrop:];
-[NSPathControlDelegate pathControl:willDisplayOpenPanel:];
-[NSPathControlDelegate pathControl:willPopUpMenu:];

@end

@protocol NSPopoverDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[NSPopoverDelegate popoverShouldClose:];
-[NSPopoverDelegate popoverShouldDetach:];
-[NSPopoverDelegate popoverDidDetach:];
-[NSPopoverDelegate detachableWindowForPopover:];
-[NSPopoverDelegate popoverWillShow:];
-[NSPopoverDelegate popoverDidShow:];
-[NSPopoverDelegate popoverWillClose:];
-[NSPopoverDelegate popoverDidClose:];

@end

@protocol NSRuleEditorDelegate <NSObject>

@required

/* required instance methods */
-[NSRuleEditorDelegate ruleEditor:numberOfChildrenForCriterion:withRowType:];
-[NSRuleEditorDelegate ruleEditor:child:forCriterion:withRowType:];
-[NSRuleEditorDelegate ruleEditor:displayValueForCriterion:inRow:];

@optional

/* optional instance methods */
-[NSRuleEditorDelegate ruleEditor:predicatePartsForCriterion:withDisplayValue:inRow:];
-[NSRuleEditorDelegate ruleEditorRowsDidChange:];

@end

@protocol NSScrollViewDelegate <NSObject>

@required

@property (Tc,S_setWantsPageAlignedHorizontalAxis:) _wantsPageAlignedHorizontalAxis;
@property (Tc,S_setWantsPageAlignedVerticalAxis:) _wantsPageAlignedVerticalAxis;

@optional

/* optional instance methods */
-[NSScrollViewDelegate didBeginScrollInScrollView:];
-[NSScrollViewDelegate didScrollInScrollView:];
-[NSScrollViewDelegate didEndScrollInScrollView:];
-[NSScrollViewDelegate scrollViewBeganMomentum:withVelocity:targetContentOffset:];
-[NSScrollViewDelegate scrollView:pageAlignedOriginOnAxis:forProposedDestination:currentOrigin:initialOrigin:velocity:];
-[NSScrollViewDelegate scrollView:didChangePresentationOrigin:active:];
-[NSScrollViewDelegate magnificationInflectionPointsForScrollView:];
-[NSScrollViewDelegate allowPanningInScrollView:];
-[NSScrollViewDelegate _wantsPageAlignedHorizontalAxis];
-[NSScrollViewDelegate _setWantsPageAlignedHorizontalAxis:];
-[NSScrollViewDelegate _wantsPageAlignedVerticalAxis];
-[NSScrollViewDelegate _setWantsPageAlignedVerticalAxis:];

@end

@protocol NSSharingServiceDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[NSSharingServiceDelegate sharingService:willShareItems:];
-[NSSharingServiceDelegate sharingService:didFailToShareItems:error:];
-[NSSharingServiceDelegate sharingService:didShareItems:];
-[NSSharingServiceDelegate sharingService:sourceFrameOnScreenForShareItem:];
-[NSSharingServiceDelegate sharingService:transitionImageForShareItem:contentRect:];
-[NSSharingServiceDelegate sharingService:sourceWindowForShareItems:sharingContentScope:];
-[NSSharingServiceDelegate anchoringViewForSharingService:showRelativeToRect:preferredEdge:];

@end

@protocol NSSharingServicePickerDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[NSSharingServicePickerDelegate sharingServicePicker:sharingServicesForItems:proposedSharingServices:];
-[NSSharingServicePickerDelegate sharingServicePicker:delegateForSharingService:];
-[NSSharingServicePickerDelegate sharingServicePicker:didChooseSharingService:];

@end

@protocol NSSplitViewDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[NSSplitViewDelegate splitView:canCollapseSubview:];
-[NSSplitViewDelegate splitView:shouldCollapseSubview:forDoubleClickOnDividerAtIndex:];
-[NSSplitViewDelegate splitView:constrainMinCoordinate:ofSubviewAt:];
-[NSSplitViewDelegate splitView:constrainMaxCoordinate:ofSubviewAt:];
-[NSSplitViewDelegate splitView:constrainSplitPosition:ofSubviewAt:];
-[NSSplitViewDelegate splitView:resizeSubviewsWithOldSize:];
-[NSSplitViewDelegate splitView:shouldAdjustSizeOfSubview:];
-[NSSplitViewDelegate splitView:shouldHideDividerAtIndex:];
-[NSSplitViewDelegate splitView:effectiveRect:forDrawnRect:ofDividerAtIndex:];
-[NSSplitViewDelegate splitView:additionalEffectiveRectOfDividerAtIndex:];
-[NSSplitViewDelegate splitViewWillResizeSubviews:];
-[NSSplitViewDelegate splitViewDidResizeSubviews:];

@end

@protocol NSStackViewDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[NSStackViewDelegate stackView:willDetachViews:];
-[NSStackViewDelegate stackView:didReattachViews:];

@end

@protocol NSTableViewDataSource <NSObject>

@required

@optional

/* optional instance methods */
-[NSTableViewDataSource numberOfRowsInTableView:];
-[NSTableViewDataSource tableView:objectValueForTableColumn:row:];
-[NSTableViewDataSource tableView:setObjectValue:forTableColumn:row:];
-[NSTableViewDataSource tableView:sortDescriptorsDidChange:];
-[NSTableViewDataSource tableView:pasteboardWriterForRow:];
-[NSTableViewDataSource tableView:draggingSession:willBeginAtPoint:forRowIndexes:];
-[NSTableViewDataSource tableView:draggingSession:endedAtPoint:operation:];
-[NSTableViewDataSource tableView:updateDraggingItemsForDrag:];
-[NSTableViewDataSource tableView:writeRowsWithIndexes:toPasteboard:];
-[NSTableViewDataSource tableView:validateDrop:proposedRow:proposedDropOperation:];
-[NSTableViewDataSource tableView:acceptDrop:row:dropOperation:];
-[NSTableViewDataSource tableView:namesOfPromisedFilesDroppedAtDestination:forDraggedRowsWithIndexes:];

@end

@protocol NSTableViewDelegate <NSControlTextEditingDelegate>

@required

@optional

/* optional instance methods */
-[NSTableViewDelegate tableView:viewForTableColumn:row:];
-[NSTableViewDelegate tableView:rowViewForRow:];
-[NSTableViewDelegate tableView:didAddRowView:forRow:];
-[NSTableViewDelegate tableView:didRemoveRowView:forRow:];
-[NSTableViewDelegate tableView:willDisplayCell:forTableColumn:row:];
-[NSTableViewDelegate tableView:shouldEditTableColumn:row:];
-[NSTableViewDelegate tableView:toolTipForCell:rect:tableColumn:row:mouseLocation:];
-[NSTableViewDelegate tableView:shouldShowCellExpansionForTableColumn:row:];
-[NSTableViewDelegate tableView:shouldTrackCell:forTableColumn:row:];
-[NSTableViewDelegate tableView:dataCellForTableColumn:row:];
-[NSTableViewDelegate selectionShouldChangeInTableView:];
-[NSTableViewDelegate tableView:shouldSelectRow:];
-[NSTableViewDelegate tableView:selectionIndexesForProposedSelection:];
-[NSTableViewDelegate tableView:shouldSelectTableColumn:];
-[NSTableViewDelegate tableView:mouseDownInHeaderOfTableColumn:];
-[NSTableViewDelegate tableView:didClickTableColumn:];
-[NSTableViewDelegate tableView:didDragTableColumn:];
-[NSTableViewDelegate tableView:heightOfRow:];
-[NSTableViewDelegate tableView:typeSelectStringForTableColumn:row:];
-[NSTableViewDelegate tableView:nextTypeSelectMatchFromRow:toRow:forString:];
-[NSTableViewDelegate tableView:shouldTypeSelectForEvent:withCurrentSearchString:];
-[NSTableViewDelegate tableView:isGroupRow:];
-[NSTableViewDelegate tableView:sizeToFitWidthOfColumn:];
-[NSTableViewDelegate tableView:shouldReorderColumn:toColumn:];
-[NSTableViewDelegate tableView:rowActionsForRow:edge:];
-[NSTableViewDelegate tableViewSelectionDidChange:];
-[NSTableViewDelegate tableViewColumnDidMove:];
-[NSTableViewDelegate tableViewColumnDidResize:];
-[NSTableViewDelegate tableViewSelectionIsChanging:];

@end

@protocol NSTextFieldDelegate <NSControlTextEditingDelegate>

@required

@optional

/* optional instance methods */
-[NSTextFieldDelegate textField:textView:candidatesForSelectedRange:];
-[NSTextFieldDelegate textField:textView:candidates:forSelectedRange:];
-[NSTextFieldDelegate textField:textView:shouldSelectCandidateAtIndex:];

@end

@protocol NSTokenFieldDelegate <NSTextFieldDelegate>

@required

@optional

/* optional instance methods */
-[NSTokenFieldDelegate tokenField:completionsForSubstring:indexOfToken:indexOfSelectedItem:];
-[NSTokenFieldDelegate tokenField:shouldAddObjects:atIndex:];
-[NSTokenFieldDelegate tokenField:displayStringForRepresentedObject:];
-[NSTokenFieldDelegate tokenField:editingStringForRepresentedObject:];
-[NSTokenFieldDelegate tokenField:representedObjectForEditingString:];
-[NSTokenFieldDelegate tokenField:writeRepresentedObjects:toPasteboard:];
-[NSTokenFieldDelegate tokenField:readFromPasteboard:];
-[NSTokenFieldDelegate tokenField:menuForRepresentedObject:];
-[NSTokenFieldDelegate tokenField:hasMenuForRepresentedObject:];
-[NSTokenFieldDelegate tokenField:styleForRepresentedObject:];

@end

@protocol NSTouchBarDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[NSTouchBarDelegate touchBar:makeItemForIdentifier:];

@end

@protocol NSUserInterfaceItemIdentification

@required

@property (T@"NSString",C) identifier;

/* required instance methods */
-[NSUserInterfaceItemIdentification identifier];
-[NSUserInterfaceItemIdentification setIdentifier:];

@optional

@end

@protocol NSValidatedUserInterfaceItem

@required

@property (T:,R) action;
@property (Tq,R) tag;

/* required instance methods */
-[NSValidatedUserInterfaceItem action];
-[NSValidatedUserInterfaceItem tag];

@optional

@end

@protocol NSWindowDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[NSWindowDelegate windowShouldClose:];
-[NSWindowDelegate windowWillReturnFieldEditor:toObject:];
-[NSWindowDelegate windowWillResize:toSize:];
-[NSWindowDelegate windowWillUseStandardFrame:defaultFrame:];
-[NSWindowDelegate windowShouldZoom:toFrame:];
-[NSWindowDelegate windowWillReturnUndoManager:];
-[NSWindowDelegate window:willPositionSheet:usingRect:];
-[NSWindowDelegate window:shouldPopUpDocumentPathMenu:];
-[NSWindowDelegate window:shouldDragDocumentWithEvent:from:withPasteboard:];
-[NSWindowDelegate window:willUseFullScreenContentSize:];
-[NSWindowDelegate window:willUseFullScreenPresentationOptions:];
-[NSWindowDelegate customWindowsToEnterFullScreenForWindow:];
-[NSWindowDelegate window:startCustomAnimationToEnterFullScreenWithDuration:];
-[NSWindowDelegate windowDidFailToEnterFullScreen:];
-[NSWindowDelegate customWindowsToExitFullScreenForWindow:];
-[NSWindowDelegate window:startCustomAnimationToExitFullScreenWithDuration:];
-[NSWindowDelegate customWindowsToEnterFullScreenForWindow:onScreen:];
-[NSWindowDelegate window:startCustomAnimationToEnterFullScreenOnScreen:withDuration:];
-[NSWindowDelegate windowDidFailToExitFullScreen:];
-[NSWindowDelegate window:willResizeForVersionBrowserWithMaxPreferredSize:maxAllowedSize:];
-[NSWindowDelegate window:willEncodeRestorableState:];
-[NSWindowDelegate window:didDecodeRestorableState:];
-[NSWindowDelegate windowDidResize:];
-[NSWindowDelegate windowDidExpose:];
-[NSWindowDelegate windowWillMove:];
-[NSWindowDelegate windowDidMove:];
-[NSWindowDelegate windowDidBecomeKey:];
-[NSWindowDelegate windowDidResignKey:];
-[NSWindowDelegate windowDidBecomeMain:];
-[NSWindowDelegate windowDidResignMain:];
-[NSWindowDelegate windowWillClose:];
-[NSWindowDelegate windowWillMiniaturize:];
-[NSWindowDelegate windowDidMiniaturize:];
-[NSWindowDelegate windowDidDeminiaturize:];
-[NSWindowDelegate windowDidUpdate:];
-[NSWindowDelegate windowDidChangeScreen:];
-[NSWindowDelegate windowDidChangeScreenProfile:];
-[NSWindowDelegate windowDidChangeBackingProperties:];
-[NSWindowDelegate windowWillBeginSheet:];
-[NSWindowDelegate windowDidEndSheet:];
-[NSWindowDelegate windowWillStartLiveResize:];
-[NSWindowDelegate windowDidEndLiveResize:];
-[NSWindowDelegate windowWillEnterFullScreen:];
-[NSWindowDelegate windowDidEnterFullScreen:];
-[NSWindowDelegate windowWillExitFullScreen:];
-[NSWindowDelegate windowDidExitFullScreen:];
-[NSWindowDelegate windowWillEnterVersionBrowser:];
-[NSWindowDelegate windowDidEnterVersionBrowser:];
-[NSWindowDelegate windowWillExitVersionBrowser:];
-[NSWindowDelegate windowDidExitVersionBrowser:];
-[NSWindowDelegate windowDidChangeOcclusionState:];

@end

@protocol QLInlinePreviewDelegate <NSObject>

@required

/* required instance methods */
-[QLInlinePreviewDelegate inlinePreview:frameForPreviewItem:];

@optional

/* optional instance methods */
-[QLInlinePreviewDelegate inlinePreview:contentFrameForPreviewItem:];
-[QLInlinePreviewDelegate inlinePreview:rolloverFrameForPreviewItem:];
-[QLInlinePreviewDelegate inlinePreview:expectedModeForPreviewItem:flavor:];
-[QLInlinePreviewDelegate inlinePreviewShouldAlwaysHandleMultiClicks:];
-[QLInlinePreviewDelegate inlinePreview:willLoadPreviewItem:];
-[QLInlinePreviewDelegate inlinePreview:didLoadPreviewItem:];
-[QLInlinePreviewDelegate inlinePreview:didChangeToState:];

@end

@protocol QLPreviewCustomView

@required

@property (T@"<QLPreviewItem>",&) previewItem;
@property (Tc,R) isLoaded;

@optional

/* optional instance methods */
-[QLPreviewCustomView close];
-[QLPreviewCustomView willShow];
-[QLPreviewCustomView didShow];
-[QLPreviewCustomView willHide];
-[QLPreviewCustomView didHide];
-[QLPreviewCustomView previewItem];
-[QLPreviewCustomView setPreviewItem:];
-[QLPreviewCustomView isLoaded];

@end

@protocol QLPreviewItem <NSObject>

@required

@property (T@"NSURL",R) previewItemURL;
@property (T@"NSString",R) previewItemTitle;
@property (T@,R) previewItemDisplayState;

/* required instance methods */
-[QLPreviewItem previewItemURL];

@optional

/* optional instance methods */
-[QLPreviewItem previewItemTitle];
-[QLPreviewItem previewItemDisplayState];

@end

@protocol QLPreviewItemPrivate <NSObject>

@required

@property (T@"NSURL",R) launchURL;
@property (T@"NSString",R) previewItemContentType;
@property (T@"NSString",R) previewItemLocalizedDescription;
@property (T@"NSString",R) previewItemDisplayName;
@property (T@"NSString",R) searchableItemUniqueIdentifier;
@property (T@"NSString",R) applicationBundleIdentifier;
@property (T@"NSString",R,C) extensionPath;
@property (T@"NSString",R,C) queryString;
@property (T@"NSString",R) searchableItemTitle;
@property (T@"NSURL",R) searchableItemURL;

@optional

/* optional instance methods */
-[QLPreviewItemPrivate calculatePreviewURL:previewData:previewProperties:previewType:];
-[QLPreviewItemPrivate createImageForMaximumSize:options:];
-[QLPreviewItemPrivate launchURL];
-[QLPreviewItemPrivate previewItemContentType];
-[QLPreviewItemPrivate previewItemLocalizedDescription];
-[QLPreviewItemPrivate previewItemDisplayName];
-[QLPreviewItemPrivate searchableItemUniqueIdentifier];
-[QLPreviewItemPrivate applicationBundleIdentifier];
-[QLPreviewItemPrivate extensionPath];
-[QLPreviewItemPrivate queryString];
-[QLPreviewItemPrivate searchableItemTitle];
-[QLPreviewItemPrivate searchableItemURL];

@end

@protocol QLPreviewPanelDataSource

@required

/* required instance methods */
-[QLPreviewPanelDataSource numberOfPreviewItemsInPreviewPanel:];
-[QLPreviewPanelDataSource previewPanel:previewItemAtIndex:];

@optional

@end

@protocol QLPreviewPanelDelegate <NSWindowDelegate>

@required

@optional

/* optional instance methods */
-[QLPreviewPanelDelegate previewPanel:handleEvent:];
-[QLPreviewPanelDelegate previewPanel:sourceFrameOnScreenForPreviewItem:];
-[QLPreviewPanelDelegate previewPanel:transitionImageForPreviewItem:contentRect:];

@end

@protocol QLPreviewViewDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[QLPreviewViewDelegate previewView:willLoadPreviewItem:];
-[QLPreviewViewDelegate previewView:didLoadPreviewItem:];
-[QLPreviewViewDelegate previewView:willShowPreviewItem:];
-[QLPreviewViewDelegate previewView:didShowPreviewItem:];
-[QLPreviewViewDelegate previewView:timedOutLoadingPreviewItem:];
-[QLPreviewViewDelegate previewView:shouldPreviewItem:];
-[QLPreviewViewDelegate previewView:customViewForPreviewItem:];
-[QLPreviewViewDelegate previewView:validateDrop:onPreviewItem:];
-[QLPreviewViewDelegate previewView:acceptDrop:onPreviewItem:];
-[QLPreviewViewDelegate previewView:writePreviewItem:toPasteboard:];
-[QLPreviewViewDelegate previewView:pasteboardWriterForPreviewItem:];
-[QLPreviewViewDelegate previewView:draggingItemsForPreviewItem:];
-[QLPreviewViewDelegate previewView:draggingSourceOperationMaskForLocal:];
-[QLPreviewViewDelegate previewView:canShowPathForItem:];

@end

@protocol QLSeamlessCloserDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[QLSeamlessCloserDelegate seamlessCloserSourcePreviewViewForPreviewItem:];
-[QLSeamlessCloserDelegate seamlessCloserSourceFrameOnScreenForPreviewItem:];
-[QLSeamlessCloserDelegate seamlessCloserTransitionImageForPreviewItem:contentRect:];

@end

@protocol SFAirDropDiscoveryControllerDelegate <NSObject>

@required

@optional

/* optional instance methods */
-[SFAirDropDiscoveryControllerDelegate discoveryControllerSettingsDidChange:];
-[SFAirDropDiscoveryControllerDelegate discoveryControllerVisibilityDidChange:];
-[SFAirDropDiscoveryControllerDelegate discoveryControllerLegacyModePropertiesDidChange:];

@end

@protocol SFWirelessSettingsControllerDelegate <NSObject>

@required

/* required instance methods */
-[SFWirelessSettingsControllerDelegate wirelessSettingsDidChange:];

@optional

@end

@protocol TBestFitStringSelectorDelegate <NSObject>

@required

/* required instance methods */
-[TBestFitStringSelectorDelegate stringSelector:didChangeMinStringWidth:maxStringWidth:];

@optional

@end

@protocol TBrowserViewDelegate <TDraggingDestinationDelegate, TSpringLoadingDestinationDelegate>

@required

/* required instance methods */
-[TBrowserViewDelegate getDropTargetNode:fromDraggingInfo:inDropTargetView:];

@optional

@end

@protocol TCoalescingNodeObserverProtocol <NSObject>

@required

@optional

/* optional instance methods */
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:nodesAdded:toObservedNode:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:nodesChanged:inObservedNode:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:nodesDeleted:fromObservedNode:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:nodesGoingAway:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:aliasesTargetChanged:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:bulkNodesAdded:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:bulkNodesChanged:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:bulkNodesDeleted:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:nodeMoved:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:nodeMDAttributeChanged:attributes:isDisplayAttributes:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:openSyncStarted:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:openSyncCompleted:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:groupDefinitionChanged:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:spotlightAttrSyncCompleted:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:syncCompleted:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:openChildListUpdated:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:childrenSpatialDataChanged:];
-[TCoalescingNodeObserverProtocol coalescingNodeObserver:queryStopped:];

@end

@protocol TCollectionViewDelegateProtocol <TBrowserViewDelegate, TFloatingInputWindowDelegateProtocol>

@required

/* required instance methods */
-[TCollectionViewDelegateProtocol handleMouseDown:];
-[TCollectionViewDelegateProtocol handleMouseDragged:];
-[TCollectionViewDelegateProtocol handleMouseUp:];
-[TCollectionViewDelegateProtocol handleKeyDown:currentKey:];
-[TCollectionViewDelegateProtocol handleQuickLookWithEvent:];
-[TCollectionViewDelegateProtocol startSelectionCoalescing:];
-[TCollectionViewDelegateProtocol endSelectionCoalescing:];

@optional

/* optional instance methods */
-[TCollectionViewDelegateProtocol collectionViewWillLayout:];
-[TCollectionViewDelegateProtocol collectionViewDidLayout:];

@end

@protocol TCollectionViewItemViewProtocol <TMarkTornDown>

@required

@property (T@"NSImage",C) iconImage;

/* required instance methods */
-[TCollectionViewItemViewProtocol dragFlockingIconImage:];
-[TCollectionViewItemViewProtocol dragFlockingTitleImage:];
-[TCollectionViewItemViewProtocol iconImage];
-[TCollectionViewItemViewProtocol setIconImage:];

@optional

@end

@protocol TColumnViewDelegate <NSBrowserDelegate>

@required

/* required instance methods */
-[TColumnViewDelegate columnView:willStartUsingItem:forColumn:];
-[TColumnViewDelegate columnView:willStopUsingItem:forColumn:];

@optional

@end

@protocol TDesktopInlinePreviewDataSource <NSObject>

@required

/* required instance methods */
-[TDesktopInlinePreviewDataSource inlinePreviewLayerIsInWindowServer];
-[TDesktopInlinePreviewDataSource inlinePreviewPropertiesForItem:];
-[TDesktopInlinePreviewDataSource inlinePreviewFrameForItem:inHostingView:];
-[TDesktopInlinePreviewDataSource inlinePreviewContentFrameForItem:inHostingView:];
-[TDesktopInlinePreviewDataSource inlinePreviewWillLoadForItem:];
-[TDesktopInlinePreviewDataSource inlinePreviewIsVisible:forItem:];

@optional

@end

@protocol TDragImageProtocol <NSObject>

@required

@optional

/* optional instance methods */
-[TDragImageProtocol isDragImageOpaque];

@end

@protocol TDraggingDestinationDelegate <NSObject>

@required

/* required instance methods */
-[TDraggingDestinationDelegate draggedTypesForDropTargetView:];

@optional

/* optional instance methods */
-[TDraggingDestinationDelegate draggingEntered:dropTargetView:];
-[TDraggingDestinationDelegate draggingUpdated:dropTargetView:];
-[TDraggingDestinationDelegate draggingExited:dropTargetView:];
-[TDraggingDestinationDelegate draggingEnded:dropTargetView:];
-[TDraggingDestinationDelegate updateDraggingItemsForDrag:dropTargetView:];
-[TDraggingDestinationDelegate prepareForDragOperation:dropTargetView:];
-[TDraggingDestinationDelegate performDragOperation:dropTargetView:];
-[TDraggingDestinationDelegate concludeDragOperation:dropTargetView:];
-[TDraggingDestinationDelegate wantsPeriodicDraggingUpdatesWithDropTargetView:];

@end

@protocol TDraggingSource <NSDraggingSource>

@required

@optional

/* optional instance methods */
-[TDraggingSource startDragInView:withEvent:];

@end

@protocol TDropOperationDelegateProtocol <TNodeTaskDelegateProtocol>

@required

/* required instance methods */
-[TDropOperationDelegateProtocol offsetSpatialData:];
-[TDropOperationDelegateProtocol useSpecialInFlightAnimation];

@optional

/* optional instance methods */
-[TDropOperationDelegateProtocol calculatePropertiesWithDrop:forNode:withPasteboardItem:pbItemIndex:inPropertyList:forcePlace:applyNow:];
-[TDropOperationDelegateProtocol calculateSpatialData:draggingItem:forcePlace:];
-[TDropOperationDelegateProtocol receivePromiseDragNode:spatialData:];
-[TDropOperationDelegateProtocol dropTargetViewForDraggingInfo:];

@end

@protocol TDuplicateTaskDelegateProtocol <TNodeTaskDelegateProtocol>

@required

@property (TB,N) nextSelectionAllowsRetarget;

/* required instance methods */
-[TDuplicateTaskDelegateProtocol nextSelectionAllowsRetarget];
-[TDuplicateTaskDelegateProtocol setNextSelectionAllowsRetarget:];

@optional

@end

@protocol TFileSystemOperationDelegateProtocol <IAsyncNodeOperationDelegateProtocol>

@required

@optional

/* optional instance methods */
-[TFileSystemOperationDelegateProtocol asyncNodeOperation:uniqueNameProc:seedFileSuffix:reservedName:];

@end

@protocol TFloatingInputWindowDelegateProtocol

@required

/* required instance methods */
-[TFloatingInputWindowDelegateProtocol handleUnicodeTextInput:atTime:];

@optional

@end

@protocol TGridLayoutControllerDelegate <NSObject>

@required

/* required instance methods */
-[TGridLayoutControllerDelegate invalidAnchorPoint];
-[TGridLayoutControllerDelegate totalNumberOfGridSpots];
-[TGridLayoutControllerDelegate anchorForIndex:offset:];
-[TGridLayoutControllerDelegate gridLayoutForRect:];
-[TGridLayoutControllerDelegate occupyGridSpots:];
-[TGridLayoutControllerDelegate clearAllItemLocations];

@optional

/* optional instance methods */
-[TGridLayoutControllerDelegate nextMajorIndexFromIndex:];

@end

@protocol TICloudBadgeButtonContainer <NSObject>

@required

/* required instance methods */
-[TICloudBadgeButtonContainer setICloudBadge:toolTip:clickHandler:];

@optional

@end

@protocol TIconOrGalleryCollectionViewDelegateProtocol <TCollectionViewDelegateProtocol>

@required

/* required instance methods */
-[TIconOrGalleryCollectionViewDelegateProtocol shrinkToFitTextViewAboutToOpenForNode:];
-[TIconOrGalleryCollectionViewDelegateProtocol shrinkToFitTextViewEditingComplete:forNode:renameOp:];
-[TIconOrGalleryCollectionViewDelegateProtocol shrinkToFitTextViewAboutToCloseForNode:];

@optional

@end

@protocol TImageAttachmentContainer <NSObject>

@required

/* required instance methods */
-[TImageAttachmentContainer setImageAttachment:toolTip:];

@optional

@end

@protocol TInfoExtractorDelegate

@required

/* required instance methods */
-[TInfoExtractorDelegate invalidateInfoTextForKeyNodes:];

@optional

@end

@protocol TInlineProgressViewContainer <NSObject>

@required

/* required instance methods */
-[TInlineProgressViewContainer setProgressStatus:];

@optional

@end

@protocol TListNameFieldDelegate <NSObject>

@required

@property (TB,N,GisEditing) editing;

/* required instance methods */
-[TListNameFieldDelegate startEditingSelectedRow];
-[TListNameFieldDelegate isEditing];
-[TListNameFieldDelegate setEditing:];

@optional

@end

@protocol TListRowViewDelegate <NSObject>

@required

/* required instance methods */
-[TListRowViewDelegate setSelectedNodes:byExtendingSelection:];
-[TListRowViewDelegate openSelection];

@optional

@end

@protocol TListViewDelegate <NSOutlineViewDelegate, TFloatingInputWindowDelegateProtocol, TDraggingDestinationDelegate, TableView_Common_Delegate, TQLPreviewWindowControllerProtocol, TMarkTornDown>

@required

@property (TB,N,GisGrouping) grouping;
@property (T{TFENode=^{OpaqueNodeRef}},N) nodeBeingReloaded;
@property (T@"FI_TListNameCellView",&,N) originalEditedNameCellView;
@property (TB,N,GisEditing) editing;
@property (T@"FI_TBrowserViewDataSource",&,N) dataSource;
@property (T@"NSEvent",&,N) mouseDownEventForDrag;

/* required instance methods */
-[TListViewDelegate headerRowView];
-[TListViewDelegate handleUnicodeTextInput:atTime:];
-[TListViewDelegate groupingByTag];
-[TListViewDelegate nodeIsGroupNode:];
-[TListViewDelegate setUserHasInteractedWithView:];
-[TListViewDelegate handleQuickLookWithEvent:];
-[TListViewDelegate menuForColumnHeaders];
-[TListViewDelegate target];
-[TListViewDelegate didChangeColumnWidthForColumn:];
-[TListViewDelegate buildBrowserParentToChildrenMap:forContainerNode:];
-[TListViewDelegate handleKeyDown:currentKey:];
-[TListViewDelegate willExpandNode:recursively:];
-[TListViewDelegate willCollapseNode:recursively:];
-[TListViewDelegate adjustNameColumnWidth];
-[TListViewDelegate selectAll:];
-[TListViewDelegate nodeIsSelected:];
-[TListViewDelegate selectedNodesCount];
-[TListViewDelegate getSelectedNodes:];
-[TListViewDelegate setSelectedNodes:byExtendingSelection:];
-[TListViewDelegate nodeBeingEdited];
-[TListViewDelegate setNodeBeingEdited:];
-[TListViewDelegate finishedShrinkToFitTextAboutToOpen:forNode:];
-[TListViewDelegate titleOfNode:didChangeTo:renameOp:];
-[TListViewDelegate commonPostMouseDown:];
-[TListViewDelegate setSelectedNodeIfAllowed:];
-[TListViewDelegate isGrouping];
-[TListViewDelegate setGrouping:];
-[TListViewDelegate nodeBeingReloaded];
-[TListViewDelegate setNodeBeingReloaded:];
-[TListViewDelegate originalEditedNameCellView];
-[TListViewDelegate setOriginalEditedNameCellView:];
-[TListViewDelegate isEditing];
-[TListViewDelegate setEditing:];
-[TListViewDelegate dataSource];
-[TListViewDelegate setDataSource:];
-[TListViewDelegate mouseDownEventForDrag];
-[TListViewDelegate setMouseDownEventForDrag:];

@optional

@end

@protocol TMarkTornDown <NSObject>

@required

@property (TB,GisTornDown) tornDown;

/* required instance methods */
-[TMarkTornDown isTornDown];
-[TMarkTornDown setTornDown:];

@optional

/* optional instance methods */
-[TMarkTornDown aboutToTearDown];

@end

@protocol TNWOperationDelegateProtocol <NSObject>

@required

@optional

/* optional instance methods */
-[TNWOperationDelegateProtocol preflightNWOperationEvent:results:opController:];
-[TNWOperationDelegateProtocol nwOperationEventNewOperation:opController:];
-[TNWOperationDelegateProtocol nwOperationEventAskUser:opController:];
-[TNWOperationDelegateProtocol nwOperationEventWaitForAnswer:opController:];
-[TNWOperationDelegateProtocol nwOperationEventCanceled:opController:];
-[TNWOperationDelegateProtocol nwOperationEventStarted:opController:];
-[TNWOperationDelegateProtocol nwOperationEventPreprocess:opController:];
-[TNWOperationDelegateProtocol nwOperationEventProgress:opController:];
-[TNWOperationDelegateProtocol nwOperationEventPostprocess:opController:];
-[TNWOperationDelegateProtocol nwOperationEventFinished:opController:];
-[TNWOperationDelegateProtocol nwOperationEventErrorOccurred:opController:];
-[TNWOperationDelegateProtocol nwOperationEventConnecting:opController:];
-[TNWOperationDelegateProtocol nwOperationEventInformation:opController:];
-[TNWOperationDelegateProtocol nwOperationEventConflict:opController:];
-[TNWOperationDelegateProtocol nwOperationEventBlocked:opController:];
-[TNWOperationDelegateProtocol nwOperationEventConverting:opController:];

@end

@protocol TNodeObserverProtocol <NSObject>

@required

@optional

/* optional instance methods */
-[TNodeObserverProtocol nodeObserver:nodeAdded:toObservedNode:];
-[TNodeObserverProtocol nodeObserver:nodeChanged:inObservedNode:property:];
-[TNodeObserverProtocol nodeObserver:nodeDeleted:fromObservedNode:];
-[TNodeObserverProtocol nodeObserver:nodeMoved:];
-[TNodeObserverProtocol nodeObserver:nodeGoingAway:];
-[TNodeObserverProtocol nodeObserver:nodeMDAttributeChanged:attributes:isDisplayAttributes:];
-[TNodeObserverProtocol nodeObserver:openSyncStarted:];
-[TNodeObserverProtocol nodeObserver:openSyncCompleted:];
-[TNodeObserverProtocol nodeObserver:syncCompleted:];
-[TNodeObserverProtocol nodeObserver:openChildListUpdated:];
-[TNodeObserverProtocol nodeObserver:aliasTargetChanged:];
-[TNodeObserverProtocol nodeObserver:childrenSpatialDataChanged:];
-[TNodeObserverProtocol nodeObserver:queryStopped:];

@end

@protocol TNodeTaskDelegateProtocol <NSObject>

@required

/* required instance methods */
-[TNodeTaskDelegateProtocol selectNodesForTask:startEditing:];

@optional

@end

@protocol TPathControlDelegate <NSPathControlDelegate>

@required

/* required instance methods */
-[TPathControlDelegate nodeForCell:];

@optional

@end

@protocol TPreviewOptionsGroupSettingsDelegete <NSObject>

@required

/* required instance methods */
-[TPreviewOptionsGroupSettingsDelegete groupDidChange:];

@optional

@end

@protocol TPropertyThumbnailExtractorDelegate <NSObject>

@required

/* required instance methods */
-[TPropertyThumbnailExtractorDelegate wantsToWaitForThumbnails];
-[TPropertyThumbnailExtractorDelegate waitForThumbnail:];

@optional

@end

@protocol TQLPreviewWindowControllerProtocol <NSObject>

@required

/* required instance methods */
-[TQLPreviewWindowControllerProtocol isBackupBrowser];

@optional

/* optional instance methods */
-[TQLPreviewWindowControllerProtocol getQuickLookNodes:];
-[TQLPreviewWindowControllerProtocol quickLookHandleEvent:];
-[TQLPreviewWindowControllerProtocol globalZoomRectForNode:];
-[TQLPreviewWindowControllerProtocol zoomImageForNode:contentRect:];
-[TQLPreviewWindowControllerProtocol quickLookSharedPreviewView];
-[TQLPreviewWindowControllerProtocol openQuickLookNode:];
-[TQLPreviewWindowControllerProtocol quickLookShouldShowOpenButtonForNode:];

@end

@protocol TReadWriteLockingProtocol

@required

/* required instance methods */
-[TReadWriteLockingProtocol lockForRead];
-[TReadWriteLockingProtocol unlockForRead];
-[TReadWriteLockingProtocol lockForWrite];
-[TReadWriteLockingProtocol unlockForWrite];

@optional

@end

@protocol TSearchCriteriaSheetDelegate

@required

/* required instance methods */
-[TSearchCriteriaSheetDelegate searchCriteriaSheetDidEnd:attributeNamesInMenu:selectedAttributeName:returnCode:contextInfo:];

@optional

@end

@protocol TSearchCriteriaViewControllerDelegate

@required

/* required instance methods */
-[TSearchCriteriaViewControllerDelegate criteriaSliceChange];
-[TSearchCriteriaViewControllerDelegate isBackupBrowser];

@optional

@end

@protocol TSearchScopeSliceControllerDelegate

@required

/* required instance methods */
-[TSearchScopeSliceControllerDelegate scopeChanged:index:];
-[TSearchScopeSliceControllerDelegate fieldChanged:nameOnly:];
-[TSearchScopeSliceControllerDelegate saveButtonPressed:];
-[TSearchScopeSliceControllerDelegate plusMinusButtonPressed:title:];
-[TSearchScopeSliceControllerDelegate scopeSetByUser:];

@optional

@end

@protocol TShrinkToFitDelegateProtocol <NSObject>

@required

/* required instance methods */
-[TShrinkToFitDelegateProtocol shrinkToFitTextViewAboutToOpen];
-[TShrinkToFitDelegateProtocol shrinkToFitTextViewEditingComplete:];
-[TShrinkToFitDelegateProtocol shrinkToFitTextViewAboutToClose];

@optional

@end

@protocol TSidebarViewDelegate <NSOutlineViewDelegate>

@required

/* required instance methods */
-[TSidebarViewDelegate rowHit:];
-[TSidebarViewDelegate axRowHit:];
-[TSidebarViewDelegate sidebarView:draggingEntered:];
-[TSidebarViewDelegate sidebarView:draggingExited:];
-[TSidebarViewDelegate sidebarView:draggingEnded:];

@optional

@end

@protocol TSpringLoadingDestinationDelegate <NSObject>

@required

@optional

@end

@protocol TStdAlertSheetClientProtocol <NSObject>

@required

/* required instance methods */
-[TStdAlertSheetClientProtocol stdAlertSheetOKButtonPressed];

@optional

/* optional instance methods */
-[TStdAlertSheetClientProtocol stdAlertSheetCancelButtonPressed];
-[TStdAlertSheetClientProtocol stdAlertSheetOtherButtonPressed];

@end

@protocol TTagColumnTableViewControllerDelegate <NSObject>

@required

/* required instance methods */
-[TTagColumnTableViewControllerDelegate browserViewControllerForTagColumn:];
-[TTagColumnTableViewControllerDelegate tagColumnTableViewController:selectedTagNodeChanged:];

@optional

@end

@protocol TThumbnailExtractorDelegate

@required

/* required instance methods */
-[TThumbnailExtractorDelegate invalidateThumbnailForKeyNodes:];
-[TThumbnailExtractorDelegate thumbnailTargetNodeForNode:];
-[TThumbnailExtractorDelegate fetchIconifiedThumbnails];

@optional

@end

@protocol TTouchBarTagsViewTagProviding <NSObject>

@required

/* required instance methods */
-[TTouchBarTagsViewTagProviding tagsAsAttributes];

@optional

@end

@protocol TTrackingAreaOwnerProtocol <NSObject>

@required

@optional

/* optional instance methods */
-[TTrackingAreaOwnerProtocol mouseEntered:];
-[TTrackingAreaOwnerProtocol mouseMoved:];
-[TTrackingAreaOwnerProtocol mouseExited:];
-[TTrackingAreaOwnerProtocol cursorUpdate:];

@end

@protocol TTypeSelectDelegate <NSObject>

@required

/* required instance methods */
-[TTypeSelectDelegate typeSelectCandidateNodes];
-[TTypeSelectDelegate typeSelectGetSelectedNodes:];
-[TTypeSelectDelegate typeSelectNode:];

@optional

/* optional instance methods */
-[TTypeSelectDelegate nodeIsDimmed:];

@end

@protocol TUpdateLayoutControllerSuspenderProtocol

@required

@property (TB,N) isUpdateLayoutControllerSuspended;
@property (TB,N) isUpdateLayoutControllerDirty;

/* required instance methods */
-[TUpdateLayoutControllerSuspenderProtocol updateLayoutController];
-[TUpdateLayoutControllerSuspenderProtocol isUpdateLayoutControllerSuspended];
-[TUpdateLayoutControllerSuspenderProtocol setIsUpdateLayoutControllerSuspended:];
-[TUpdateLayoutControllerSuspenderProtocol isUpdateLayoutControllerDirty];
-[TUpdateLayoutControllerSuspenderProtocol setIsUpdateLayoutControllerDirty:];

@optional

@end

@protocol TableView_Common_Delegate <NSObject>

@required

@property (T{TFENode=^{OpaqueNodeRef}}) nodeToDoubleClick;

/* required instance methods */
-[TableView_Common_Delegate canClickDimmedNodes];
-[TableView_Common_Delegate clickedOnDisabledNode:];
-[TableView_Common_Delegate nodeIsDimmed:];
-[TableView_Common_Delegate setSelectionHasBeenHandled:];
-[TableView_Common_Delegate nodeToDoubleClick];
-[TableView_Common_Delegate setNodeToDoubleClick:];

@optional

@end

@interface FIAirDropListViewCellView : NSTableCellView {
    /* instance variables */
    @"FI_TAirDropProgressView" _progressView;
    @"NSView" _avatarView;
    @"FI_TButton" _cancelButton;
    @"FI_TUpdateLayerView" _pressedStateOverlayView;
    @"FI_TTextField" _statusTextField;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _cancellableBinder;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _percentCompleteBinder;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _indeterminateProgressBinder;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _contactBinder;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _personNameBinder;
    {TNSRef<CNAvatarViewController, void>="fRef"@"CNAvatarViewController"} _avatarViewController;
    B _isCancellable;
    @"NSLayoutConstraint" _cancelButtonWidthConstraint;
    d _defaultCancelButtonWidth;
    @"NSLayoutConstraint" _subtitleToCancelButtonGapConstraint;
    d _defaultSubtitleToCancelButtonGap;
    B _pressed;
    @"NSString" _statusStr;
    @"NSString" _personNameStr;
    {function<bool (FIAirDropListViewCellView *)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<bool (FIAirDropListViewCellView *)>}} _ignoreClickHandler;
    {function<void (FIAirDropListViewCellView *)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void (FIAirDropListViewCellView *)>}} _clickHandler;
}

@property (T@"FI_TTextField",R,&,D) machineNameTxtFld;
@property (T@"FI_TTextField",R,&,V_statusTextField) statusTextField;
@property (T@"NSString",R,&,V_statusStr) statusStr;
@property (T@"NSString",&,V_personNameStr) personNameStr;
@property (TB,GisPressed,V_pressed) pressed;
@property (TB,D,GisCancellable) cancellable;
@property (T@"CNAvatarCache",&,D) sharedAvatarCache;
@property (T{function<bool (FIAirDropListViewCellView *)>={type=[32C]}^{__base<bool (FIAirDropListViewCellView *)>}},N,V_ignoreClickHandler) ignoreClickHandler;
@property (T{function<void (FIAirDropListViewCellView *)>={type=[32C]}^{__base<void (FIAirDropListViewCellView *)>}},N,V_clickHandler) clickHandler;

/* instance methods */
-[FIAirDropListViewCellView awakeFromNib];
-[FIAirDropListViewCellView dealloc];
-[FIAirDropListViewCellView prepareForReuse];
-[FIAirDropListViewCellView machineNameTxtFld];
-[FIAirDropListViewCellView iconImageView];
-[FIAirDropListViewCellView sharedAvatarCache];
-[FIAirDropListViewCellView setSharedAvatarCache:];
-[FIAirDropListViewCellView isCancellable];
-[FIAirDropListViewCellView setCancellable:];
-[FIAirDropListViewCellView cancelButtonPressed:];
-[FIAirDropListViewCellView handleClick];
-[FIAirDropListViewCellView _hitTestWithLocalPoint:];
-[FIAirDropListViewCellView hitTest:];
-[FIAirDropListViewCellView mouseDown:];
-[FIAirDropListViewCellView mouseDragged:];
-[FIAirDropListViewCellView mouseUp:];
-[FIAirDropListViewCellView accessibilityPerformPress];
-[FIAirDropListViewCellView statusTextField];
-[FIAirDropListViewCellView ignoreClickHandler];
-[FIAirDropListViewCellView setIgnoreClickHandler:];
-[FIAirDropListViewCellView clickHandler];
-[FIAirDropListViewCellView setClickHandler:];
-[FIAirDropListViewCellView statusStr];
-[FIAirDropListViewCellView personNameStr];
-[FIAirDropListViewCellView setPersonNameStr:];
-[FIAirDropListViewCellView isPressed];
-[FIAirDropListViewCellView setPressed:];

@end

@interface FIAirDropListViewController : FI_TTableViewController <TMarkTornDown> {
    /* instance variables */
    {function<void (const TFENode &)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void (const TFENode &)>}} _clickHandler;
    {vector<TNotificationCenterObserver, std::__1::allocator<TNotificationCenterObserver> >="__begin_"^{TNotificationCenterObserver}"__end_"^{TNotificationCenterObserver}"__end_cap_"{__compressed_pair<TNotificationCenterObserver *, std::__1::allocator<TNotificationCenterObserver> >="__value_"^{TNotificationCenterObserver}}} _notificationObservers;
    {CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}} _hoverOverCellRect;
    d _establishedHoverOverCellAt;
    d _lastUpdatedDataSourceAt;
    {TNSRef<CNAvatarCache, void>="fRef"@"CNAvatarCache"} _avatarCache;
    {TNSRef<NSTrackingArea, void>="fRef"@"NSTrackingArea"} _trackingArea;
    B _repopulating;
    @"FI_TTouchBarScrollingStackViewController" _weakTouchBarAirDropParticipantsViewController;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _closeImage;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _blankImage;
    B tornDown;
}

@property (T@"FI_TTouchBarScrollingStackViewController",R,W,N,V_weakTouchBarAirDropParticipantsViewController) airDropParticipantsViewController;
@property (TB,GisTornDown,VtornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FIAirDropListViewController initCommon];
-[FIAirDropListViewController viewLoaded];
-[FIAirDropListViewController aboutToTearDown];
-[FIAirDropListViewController dataSourceClass];
-[FIAirDropListViewController clickHandler];
-[FIAirDropListViewController setClickHandler:];
-[FIAirDropListViewController tableViewDidMoveToWindow];
-[FIAirDropListViewController nodeForRow:];
-[FIAirDropListViewController rowForNode:];
-[FIAirDropListViewController hoveringOverRow];
-[FIAirDropListViewController reestablishHoverOverRow];
-[FIAirDropListViewController mouseMoved:];
-[FIAirDropListViewController mouseEntered:];
-[FIAirDropListViewController mouseExited:];
-[FIAirDropListViewController tableView:viewForTableColumn:row:];
-[FIAirDropListViewController tableView:didAddRowView:forRow:];
-[FIAirDropListViewController tableView:didRemoveRowView:forRow:];
-[FIAirDropListViewController selectionShouldChangeInTableView:];
-[FIAirDropListViewController rowBoundingRectSize:];
-[FIAirDropListViewController flashOverlayScroller];
-[FIAirDropListViewController scrollRowForNode:to:squeezeOutContentInsetsOnly:];
-[FIAirDropListViewController resetContentInsets];
-[FIAirDropListViewController resetContentInsetsIfNeeded];
-[FIAirDropListViewController scrollHoverOverRowToCorrectOffset];
-[FIAirDropListViewController clipViewBoundsDidChange];
-[FIAirDropListViewController airDropParticipantsViewController];
-[FIAirDropListViewController _airDropParticipantsViewControllerNoLoad];
-[FIAirDropListViewController updateTouchBarAirDropParticipantsStackView];
-[FIAirDropListViewController isTornDown];
-[FIAirDropListViewController setTornDown:];

@end

@interface FIAirDropListViewDataSource : FI_TTableViewDataSource <TCoalescingNodeObserverProtocol> {
    /* instance variables */
    {shared_ptr<TCoalescingNodeObserverCocoaBridge>="__ptr_"^{TCoalescingNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _nodeObserver;
    {TNSRef<CNContactStore, void>="fRef"@"CNContactStore"} _contactStore;
    i _animatingRefresh;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _hoveringOver;
}

@property (T{TFENode=^{OpaqueNodeRef}},V_hoveringOver) hoveringOver;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FIAirDropListViewDataSource initCommon];
-[FIAirDropListViewDataSource awakeCommon];
-[FIAirDropListViewDataSource aboutToTearDown];
-[FIAirDropListViewDataSource prepareContent];
-[FIAirDropListViewDataSource numberOfRowsInTableView:];
-[FIAirDropListViewDataSource tableView:objectValueForTableColumn:row:];
-[FIAirDropListViewDataSource refresh];
-[FIAirDropListViewDataSource listViewItemForPersonNode:];
-[FIAirDropListViewDataSource coalescingNodeObserver:nodesAdded:toObservedNode:];
-[FIAirDropListViewDataSource coalescingNodeObserver:nodesDeleted:fromObservedNode:];
-[FIAirDropListViewDataSource coalescingNodeObserver:nodesChanged:inObservedNode:];
-[FIAirDropListViewDataSource coalescingNodeObserver:openSyncCompleted:];
-[FIAirDropListViewDataSource coalescingNodeObserver:openChildListUpdated:];
-[FIAirDropListViewDataSource hoveringOver];
-[FIAirDropListViewDataSource setHoveringOver:];

@end

@interface FIAirDropListViewItem : FI_TTableViewItem {
    /* instance variables */
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _node;
    d _percentComplete;
    B _isCancellable;
    B _isIndeterminateProgress;
}

@property (T@"NSString",D,N) stateText;
@property (Td,N,V_percentComplete) percentComplete;
@property (TB,N,GisCancellable,V_isCancellable) cancellable;
@property (TB,N,GisIndeterminateProgress,V_isIndeterminateProgress) indeterminateProgress;
@property (T{TFENode=^{OpaqueNodeRef}},R,V_node) node;
@property (T@"NSString",R,D) machineName;
@property (T@"NSString",R,D) personName;
@property (T@"NSImage",R,D) icon;
@property (T@"CNContact",R,D) contact;

/* instance methods */
-[FIAirDropListViewItem initWithNode:];
-[FIAirDropListViewItem copyWithZone:];
-[FIAirDropListViewItem update:darkBackground:];
-[FIAirDropListViewItem updatePersonName];
-[FIAirDropListViewItem isEqual:];
-[FIAirDropListViewItem machineName];
-[FIAirDropListViewItem personName];
-[FIAirDropListViewItem stateText];
-[FIAirDropListViewItem setStateText:];
-[FIAirDropListViewItem icon];
-[FIAirDropListViewItem contact];
-[FIAirDropListViewItem percentComplete];
-[FIAirDropListViewItem setPercentComplete:];
-[FIAirDropListViewItem isCancellable];
-[FIAirDropListViewItem setCancellable:];
-[FIAirDropListViewItem isIndeterminateProgress];
-[FIAirDropListViewItem setIndeterminateProgress:];
-[FIAirDropListViewItem node];

@end

@interface FIAirDropRadialProgressButton : FI_TButton {
    /* instance variables */
    {TNSRef<FIRadialProgressView, void>="fRef"@"FIRadialProgressView"} _radialProgressView;
    {TNSRef<CNAvatarViewController, void>="fRef"@"CNAvatarViewController"} _avatarViewController;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _closeImage;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _blankImage;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _icon;
    d _percentComplete;
    B _isCancellable;
    {vector<TKeyValueBinder, std::__1::allocator<TKeyValueBinder> >="__begin_"^{TKeyValueBinder}"__end_"^{TKeyValueBinder}"__end_cap_"{__compressed_pair<TKeyValueBinder *, std::__1::allocator<TKeyValueBinder> >="__value_"^{TKeyValueBinder}}} _bindings;
    {TNSRef<FIAirDropListViewItem, void>="fRef"@"FIAirDropListViewItem"} _airDropListViewItem;
    {vector<TKeyValueObserver, std::__1::allocator<TKeyValueObserver> >="__begin_"^{TKeyValueObserver}"__end_"^{TKeyValueObserver}"__end_cap_"{__compressed_pair<TKeyValueObserver *, std::__1::allocator<TKeyValueObserver> >="__value_"^{TKeyValueObserver}}} _keyValueObservers;
}

@property (T@"NSImage",C,N) icon;
@property (T@"CNAvatarViewController",R,&,N) avatarViewController;
@property (T@"FIAirDropListViewItem",&,N) airDropListViewItem;
@property (Td,N,V_percentComplete) percentComplete;
@property (TB,N,GisCancellable,V_isCancellable) cancellable;
@property (T@"CNAvatarCache",&,N) sharedAvatarCache;

/* instance methods */
-[FIAirDropRadialProgressButton initWithFrame:];
-[FIAirDropRadialProgressButton dealloc];
-[FIAirDropRadialProgressButton layout];
-[FIAirDropRadialProgressButton airDropListViewItem];
-[FIAirDropRadialProgressButton avatarViewController];
-[FIAirDropRadialProgressButton sharedAvatarCache];
-[FIAirDropRadialProgressButton setSharedAvatarCache:];
-[FIAirDropRadialProgressButton icon];
-[FIAirDropRadialProgressButton setIcon:];
-[FIAirDropRadialProgressButton setCancellable:];
-[FIAirDropRadialProgressButton updateImagesAndIcons];
-[FIAirDropRadialProgressButton setPercentComplete:];
-[FIAirDropRadialProgressButton setAirDropListViewItem:];
-[FIAirDropRadialProgressButton percentComplete];
-[FIAirDropRadialProgressButton isCancellable];

@end

@interface FIAirDropView : NSView {
    /* instance variables */
    @ _controller;
    @ _reserved;
    {TNSRef<FIAirDropViewGutsController, void>="fRef"@"FIAirDropViewGutsController"} _gutsController;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _isTransferInProgressObserver;
    B _isTransferInProgress;
}

@property (T@"<FIAirDropViewDelegate>",W,D) delegate;
@property (T@"NSArray",C,D) urlsToSend;
@property (TB,R,N,V_isTransferInProgress) isTransferInProgress;
@property (T@"NSImage",C,D) largeThumbnail;
@property (T@"NSImage",C) mediumThumbnail;
@property (T@"NSImage",C,D) smallThumbnail;
@property (T@"NSString",C,D) clientBundleID;

/* instance methods */
-[FIAirDropView _commonAirDropViewInit];
-[FIAirDropView initWithFrame:];
-[FIAirDropView initWithCoder:];
-[FIAirDropView dealloc];
-[FIAirDropView delegate];
-[FIAirDropView setDelegate:];
-[FIAirDropView urlsToSend];
-[FIAirDropView setUrlsToSend:];
-[FIAirDropView largeThumbnail];
-[FIAirDropView setLargeThumbnail:];
-[FIAirDropView mediumThumbnail];
-[FIAirDropView setMediumThumbnail:];
-[FIAirDropView smallThumbnail];
-[FIAirDropView setSmallThumbnail:];
-[FIAirDropView clientBundleID];
-[FIAirDropView setClientBundleID:];
-[FIAirDropView setIsTransferInProgress:];
-[FIAirDropView send];
-[FIAirDropView cancel];
-[FIAirDropView recipientNames];
-[FIAirDropView fileImageFrame];
-[FIAirDropView isTransferInProgress];

@end

@interface FIAirDropViewGutsController : FI_TViewController <NSTouchBarDelegate, TNWOperationDelegateProtocol, TMarkTornDown> {
    /* instance variables */
    {TNSWeakPtr<NSObject<FIAirDropViewDelegate>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
    i _delegateRespondsToMask;
    {TNSRef<NSArray<NSURL *>, void>="fRef"@"NSArray"} _urlsToSend;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _largeThumbnail;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _mediumThumbnail;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _smallThumbnail;
    {TNSRef<NSString, void>="fRef"@"NSString"} _clientBundleID;
    @"FIAirDropListViewController" _listViewController;
    @"FI_TImageView" _airDropLogoImageView;
    @"FI_TTextField" _explanationTextFld;
    @"FI_TButton" _turnOnWiFiBluetoothButton;
    @"FI_TButton" _doneButton;
    @"FI_TUpdateLayerView" _fileImagePlaceholderView;
    {TNSRef<NSObject<FI_TAirDropNotAvailableDelegateProtocol>, void>="fRef"@"NSObject<FI_TAirDropNotAvailableDelegateProtocol>"} _airDropNotAvailableDelegate;
    {TNSRef<FI_TAirDropDiscoveryController, void>="fRef"@"FI_TAirDropDiscoveryController"} _discoveryController;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _viewDidMoveToWindowObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _windowDidChangeOcclusionStateObserver;
    B _isObservingAirDropNode;
    {TNSRef<NSTimer, void>="fRef"@"NSTimer"} _windowOccludedTeardownTimer;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _availableStateChangedObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _isLegacyMachineObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _isLegacyModeEnabledObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _arrangedObjectsCountObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _touchBarTransferStartedObserver;
    {recursive_mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} _senderOpControllersLock;
    {vector<std::__1::unique_ptr<TAirDropSenderOperationController, std::__1::default_delete<TAirDropSenderOperationController> >, std::__1::allocator<std::__1::unique_ptr<TAirDropSenderOperationController, std::__1::default_delete<TAirDropSenderOperationController> > > >="__begin_"^{unique_ptr<TAirDropSenderOperationController, std::__1::default_delete<TAirDropSenderOperationController> >}"__end_"^{unique_ptr<TAirDropSenderOperationController, std::__1::default_delete<TAirDropSenderOperationController> >}"__end_cap_"{__compressed_pair<std::__1::unique_ptr<TAirDropSenderOperationController, std::__1::default_delete<TAirDropSenderOperationController> > *, std::__1::allocator<std::__1::unique_ptr<TAirDropSenderOperationController, std::__1::default_delete<TAirDropSenderOperationController> > > >="__value_"^{unique_ptr<TAirDropSenderOperationController, std::__1::default_delete<TAirDropSenderOperationController> >}}} _senderOpControllers;
    B _atLeastOneTransferStarted;
    {TNSRef<NSTouchBar, void>="fRef"@"NSTouchBar"} _participantsTouchBar;
    {TNSRef<NSCustomTouchBarItem, void>="fRef"@"NSCustomTouchBarItem"} _participantsTouchBarItem;
    {TNSRef<NSCustomTouchBarItem, void>="fRef"@"NSCustomTouchBarItem"} _escapeKeyTouchBarItem;
    {TNSRef<NSTouchBar, void>="fRef"@"NSTouchBar"} _airDropNotAvailableTouchBar;
    {TNSRef<NSCustomTouchBarItem, void>="fRef"@"NSCustomTouchBarItem"} _turnOnWiFiBluetoothTouchBarItem;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _turnOnWiFiBluetoothTouchBarButtonTitleBinder;
    B tornDown;
}

@property (T@"NSObject<FIAirDropViewDelegate>",W,D,N) delegate;
@property (T@"NSArray",C,D,N) urlsToSend;
@property (T@"NSImage",C,D,N) largeThumbnail;
@property (T@"NSImage",C,D,N) mediumThumbnail;
@property (T@"NSImage",C,D,N) smallThumbnail;
@property (T@"NSString",C,D,N) clientBundleID;
@property (T@"FIAirDropView",R,&,D,N) airDropView;
@property (T{CGRect={CGPoint=dd}{CGSize=dd}},R,D,N) fileImageFrame;
@property (TB,R,D,N) hideExplanationTextFld;
@property (TB,R,N) isTransferInProgress;
@property (TB,R,N,V_atLeastOneTransferStarted) atLeastOneTransferStarted;
@property (TB,GisTornDown,VtornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FIAirDropViewGutsController initCommon];
-[FIAirDropViewGutsController dealloc];
-[FIAirDropViewGutsController nibName];
-[FIAirDropViewGutsController viewLoaded];
-[FIAirDropViewGutsController aboutToTearDown];
-[FIAirDropViewGutsController viewDidMoveToWindow];
-[FIAirDropViewGutsController delegate];
-[FIAirDropViewGutsController setDelegate:];
-[FIAirDropViewGutsController urlsToSend];
-[FIAirDropViewGutsController setUrlsToSend:];
-[FIAirDropViewGutsController largeThumbnail];
-[FIAirDropViewGutsController setLargeThumbnail:];
-[FIAirDropViewGutsController mediumThumbnail];
-[FIAirDropViewGutsController setMediumThumbnail:];
-[FIAirDropViewGutsController smallThumbnail];
-[FIAirDropViewGutsController setSmallThumbnail:];
-[FIAirDropViewGutsController clientBundleID];
-[FIAirDropViewGutsController setClientBundleID:];
-[FIAirDropViewGutsController airDropView];
-[FIAirDropViewGutsController fileImageFrame];
-[FIAirDropViewGutsController hideExplanationTextFld];
-[FIAirDropViewGutsController isTransferInProgress];
-[FIAirDropViewGutsController isAirDropAvailable];
-[FIAirDropViewGutsController airDropAvailabilityChanged];
-[FIAirDropViewGutsController configureForAirDropAvailability];
-[FIAirDropViewGutsController updateDataSource:senderOpController:];
-[FIAirDropViewGutsController sendToNode:];
-[FIAirDropViewGutsController cancelNode:];
-[FIAirDropViewGutsController cancel];
-[FIAirDropViewGutsController updateExplanationText];
-[FIAirDropViewGutsController resumeOperation:];
-[FIAirDropViewGutsController cancelOperation:];
-[FIAirDropViewGutsController cancelOperations];
-[FIAirDropViewGutsController doneButtonPressed:];
-[FIAirDropViewGutsController cancelButtonPressed:];
-[FIAirDropViewGutsController personClicked:];
-[FIAirDropViewGutsController keyDown:];
-[FIAirDropViewGutsController windowDidChangeOcclusionState:];
-[FIAirDropViewGutsController windowOccludedTeardownTimerDidFire];
-[FIAirDropViewGutsController resumeAirDropDiscovery];
-[FIAirDropViewGutsController suspendAirDropDiscovery];
-[FIAirDropViewGutsController makeTouchBar];
-[FIAirDropViewGutsController touchBar:makeItemForIdentifier:];
-[FIAirDropViewGutsController tellDelegateDoneButtonPressed];
-[FIAirDropViewGutsController tellDelegateCancelButtonPressed];
-[FIAirDropViewGutsController nwOperationEventAskUser:opController:];
-[FIAirDropViewGutsController nwOperationEventConnecting:opController:];
-[FIAirDropViewGutsController nwOperationEventWaitForAnswer:opController:];
-[FIAirDropViewGutsController nwOperationEventBlocked:opController:];
-[FIAirDropViewGutsController nwOperationEventStarted:opController:];
-[FIAirDropViewGutsController nwOperationEventPreprocess:opController:];
-[FIAirDropViewGutsController nwOperationEventProgress:opController:];
-[FIAirDropViewGutsController nwOperationEventPostprocess:opController:];
-[FIAirDropViewGutsController nwOperationEventConflict:opController:];
-[FIAirDropViewGutsController nwOperationEventCanceled:opController:];
-[FIAirDropViewGutsController nwOperationEventErrorOccurred:opController:];
-[FIAirDropViewGutsController nwOperationEventFinished:opController:];
-[FIAirDropViewGutsController nwOperationEventConverting:opController:];
-[FIAirDropViewGutsController atLeastOneTransferStarted];
-[FIAirDropViewGutsController isTornDown];
-[FIAirDropViewGutsController setTornDown:];

@end

@interface FIAppCentricContainerController : FIContainerController

/* class methods */
+[FIAppCentricContainerController initialize];

/* instance methods */
-[FIAppCentricContainerController acGutsController];
-[FIAppCentricContainerController isAppCentric];
-[FIAppCentricContainerController nodeViewSettings];
-[FIAppCentricContainerController defaultSearchScope];
-[FIAppCentricContainerController canShare];
-[FIAppCentricContainerController allowsNewDocumentButton];
-[FIAppCentricContainerController shouldShowSidebarSplitter];
-[FIAppCentricContainerController saveShowSidebarStateToPrefs];
-[FIAppCentricContainerController configureAccessoryViews:];
-[FIAppCentricContainerController searchFieldCancel];

@end

@interface FIArrangeByMenuController : FI_TArrangeByMenuController {
    /* instance variables */
    B _configuredArrangeByMenu;
    B _configuredSortByMenu;
    {TNSWeakPtr<FI_TBrowserContainerController, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakContainerController;
    B _inSavePanel;
}

@property (TB,N,V_inSavePanel) inSavePanel;
@property (T@"FI_TBrowserContainerController",W,D) containerController;

/* instance methods */
-[FIArrangeByMenuController initWithViewSettings:containerController:];
-[FIArrangeByMenuController containerController];
-[FIArrangeByMenuController setContainerController:];
-[FIArrangeByMenuController configureMenu:forArrange:];
-[FIArrangeByMenuController arrangeByMenu];
-[FIArrangeByMenuController sortByMenu];
-[FIArrangeByMenuController inSavePanel];
-[FIArrangeByMenuController setInSavePanel:];

@end

@interface FIBrowseBySizeContainerController : FI_TBrowserContainerController {
    /* instance variables */
    {vector<TString, std::__1::allocator<TString> >="__begin_"^{TString}"__end_"^{TString}"__end_cap_"{__compressed_pair<TString *, std::__1::allocator<TString> >="__value_"^{TString}}} _excludedPaths;
}

/* instance methods */
-[FIBrowseBySizeContainerController commonFinishInitialization:];
-[FIBrowseBySizeContainerController configureAccessoryViews:];
-[FIBrowseBySizeContainerController shouldShowSidebarSplitter];
-[FIBrowseBySizeContainerController canBrowseNode:];
-[FIBrowseBySizeContainerController canDuplicateItems];
-[FIBrowseBySizeContainerController canRenameItems];
-[FIBrowseBySizeContainerController canMoveItemsToTrash];
-[FIBrowseBySizeContainerController quickLookShouldShowOpenButtonForNode:];
-[FIBrowseBySizeContainerController shouldTypeSelectForEvent:withCurrentSearchString:];
-[FIBrowseBySizeContainerController urlIsDimmed:];
-[FIBrowseBySizeContainerController panelDisableNode:];
-[FIBrowseBySizeContainerController allowsBrowsingPackages];
-[FIBrowseBySizeContainerController setExcludedPaths:];
-[FIBrowseBySizeContainerController nodeIsExcluded:];
-[FIBrowseBySizeContainerController nodeIsDimmed:];
-[FIBrowseBySizeContainerController canSelectNode:];
-[FIBrowseBySizeContainerController allowsMultipleSelection];
-[FIBrowseBySizeContainerController canClickDimmedNodes];
-[FIBrowseBySizeContainerController clickedOnDisabledNode:];
-[FIBrowseBySizeContainerController openSelection];
-[FIBrowseBySizeContainerController openLocation:origin:];
-[FIBrowseBySizeContainerController cmdShowInFinder:];
-[FIBrowseBySizeContainerController nodeViewSettings];

@end

@interface FIBrowseBySizeGutsController : FI_TViewController <BrowserContainerTargeting, BrowserContainerSearching, BrowserContainerDelegate> {
    /* instance variables */
    @"FI_TBrowserContentViewController" _contentViewController;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _activeContainerBinder;
    {TNSRef<FI_TContainerLayoutManager, void>="fRef"@"FI_TContainerLayoutManager"} _containerLayoutManager;
    {TNSRef<NSArray<NSURL *>, void>="fRef"@"NSArray"} _excludedURLs;
    {vector<TString, std::__1::allocator<TString> >="__begin_"^{TString}"__end_"^{TString}"__end_cap_"{__compressed_pair<TString *, std::__1::allocator<TString> >="__value_"^{TString}}} _excludedPaths;
    @"FIBrowseBySizeContainerController" _activeContainer;
    @"_FIBrowseBySizeView" _browseBySizeView;
    @"NSArray" _selectedURLs;
}

@property (T@"FIBrowseBySizeContainerController",&,N,V_activeContainer) activeContainer;
@property (T@"_FIBrowseBySizeView",N,V_browseBySizeView) browseBySizeView;
@property (T@"NSArray",C,N) excludedURLs;
@property (T@"NSURL",C,N) directoryURL;
@property (T@"NSArray",C,N,V_selectedURLs) selectedURLs;

/* instance methods */
-[FIBrowseBySizeGutsController initWithView:];
-[FIBrowseBySizeGutsController nibName];
-[FIBrowseBySizeGutsController viewLoaded];
-[FIBrowseBySizeGutsController dealloc];
-[FIBrowseBySizeGutsController viewDidAppear];
-[FIBrowseBySizeGutsController setInitialTarget];
-[FIBrowseBySizeGutsController setDirectoryURL:];
-[FIBrowseBySizeGutsController directoryURL];
-[FIBrowseBySizeGutsController setExcludedURLs:];
-[FIBrowseBySizeGutsController excludedURLs];
-[FIBrowseBySizeGutsController setTarget:withViewStyle:];
-[FIBrowseBySizeGutsController shouldShowRecents];
-[FIBrowseBySizeGutsController activeBrowserViewController];
-[FIBrowseBySizeGutsController didChangeSelection];
-[FIBrowseBySizeGutsController aboutToDestroyBrowserView];
-[FIBrowseBySizeGutsController canBrowseNode:];
-[FIBrowseBySizeGutsController containerViewStyleChanged:];
-[FIBrowseBySizeGutsController containerTargetWillChange:];
-[FIBrowseBySizeGutsController containerTargetDidChange:];
-[FIBrowseBySizeGutsController containerHistoryDidChange:];
-[FIBrowseBySizeGutsController container:adjustProposedTargetPath:];
-[FIBrowseBySizeGutsController containerForgetSpringState:];
-[FIBrowseBySizeGutsController containerQuerySearchUTIs:];
-[FIBrowseBySizeGutsController toolbarSearchFieldIsVisible];
-[FIBrowseBySizeGutsController toolbarSearchField];
-[FIBrowseBySizeGutsController toolbarMakeSearchFieldFirstResponder];
-[FIBrowseBySizeGutsController toolbarHistorySearchTemplate];
-[FIBrowseBySizeGutsController searchDidBeginWithScopes:selectedScopeIndex:];
-[FIBrowseBySizeGutsController searchWasChanged];
-[FIBrowseBySizeGutsController containerWindowState:];
-[FIBrowseBySizeGutsController containerInBrowseMode:];
-[FIBrowseBySizeGutsController containerSelectionChanged:];
-[FIBrowseBySizeGutsController containerContentChanged:];
-[FIBrowseBySizeGutsController containerWindowDidChange:];
-[FIBrowseBySizeGutsController containerCloseContainer:];
-[FIBrowseBySizeGutsController containerConnectBackupDelegate:];
-[FIBrowseBySizeGutsController containerValidateToolbarItem:];
-[FIBrowseBySizeGutsController browserViewContainerControllerForContainer:];
-[FIBrowseBySizeGutsController activeContainer];
-[FIBrowseBySizeGutsController setActiveContainer:];
-[FIBrowseBySizeGutsController browseBySizeView];
-[FIBrowseBySizeGutsController setBrowseBySizeView:];
-[FIBrowseBySizeGutsController selectedURLs];
-[FIBrowseBySizeGutsController setSelectedURLs:];

@end

@interface FIContainerController : FI_TBrowserContainerController {
    /* instance variables */
    B _historyDisabled;
}

@property (TB,N,V_historyDisabled) historyDisabled;
@property (TB,R,N) downloadsUbiquitousContents;

/* class methods */
+[FIContainerController _mediaBrowserTypeForNode:];
+[FIContainerController _mediaBrowserTypeForTargetPath:];
+[FIContainerController _isMediaBrowserNode:];
+[FIContainerController _isMediaBrowserInTargetPath:];

/* instance methods */
-[FIContainerController gutsController];
-[FIContainerController sidebarInitiallyVisible];
-[FIContainerController _replaceUnresolvedTarget:withTarget:];
-[FIContainerController browserClassForViewStyle:];
-[FIContainerController shouldShowPathBarForTarget:];
-[FIContainerController shouldShowSidebarSplitter];
-[FIContainerController sidebarTarget];
-[FIContainerController nodeIsOurICloud:];
-[FIContainerController reduceRootedPath:];
-[FIContainerController setMediaBrowserShownTypes:];
-[FIContainerController destroyBrowserView:];
-[FIContainerController aboutToTearDown];
-[FIContainerController _updateViewStyle:];
-[FIContainerController historyChanged];
-[FIContainerController downloadsUbiquitousContents];
-[FIContainerController gotoHistoryEntry:];
-[FIContainerController backForwardCommon:];
-[FIContainerController addCurrentTargetPathToHistory];
-[FIContainerController addToHistory:windowState:];
-[FIContainerController _nodeForLastMediaBrowserMode];
-[FIContainerController setPreferredViewStyle:];
-[FIContainerController setViewStyle:];
-[FIContainerController viewDidSyncToDataSource:];
-[FIContainerController saveQuery:];
-[FIContainerController _historySearchTemplateMenu];
-[FIContainerController inBrowseMode];
-[FIContainerController _backupBrowserSnapshotPath];
-[FIContainerController searchFieldTextChanged];
-[FIContainerController searchTextChanged:];
-[FIContainerController searchWasChanged];
-[FIContainerController disableHistoryAndDoWork:];
-[FIContainerController previewPanel:shouldShowOpenButtonForItem:];
-[FIContainerController quickLookShouldShowOpenButtonForNode:];
-[FIContainerController canBrowseNode:];
-[FIContainerController shouldTypeSelectForEvent:withCurrentSearchString:];
-[FIContainerController urlIsDimmed:];
-[FIContainerController panelDisableNode:];
-[FIContainerController prefetchEnableStates:];
-[FIContainerController allowsBrowsingPackages];
-[FIContainerController nodeIsDimmed:];
-[FIContainerController canSelectNode:];
-[FIContainerController allowsMultipleSelection];
-[FIContainerController canClickDimmedNodes];
-[FIContainerController clickedOnDisabledNode:];
-[FIContainerController openSelection];
-[FIContainerController openLocation:origin:];
-[FIContainerController canDuplicateItems];
-[FIContainerController canMoveItemsToTrash];
-[FIContainerController canShare];
-[FIContainerController shouldEnableShareButton];
-[FIContainerController openQuickLookNode:];
-[FIContainerController setHidesSharedItems:];
-[FIContainerController hidesSharedSharedItems];
-[FIContainerController validateToggleHideExtension:];
-[FIContainerController cmdToggleHideExtension:];
-[FIContainerController appCustomMenuItemsForNodes:];
-[FIContainerController historyDisabled];
-[FIContainerController setHistoryDisabled:];

@end

@interface FIFinderSyncExtensionHost_Badging : NSExtensionContext <FIFinderSyncExtensionHostProtocol, NSMenuDelegate> {
    /* instance variables */
    {TNSRef<NSObject<FIFinderSyncExtensionProtocol>, void>="fRef"@"NSObject<FIFinderSyncExtensionProtocol>"} _remote;
    @"NSExtension" _extension;
    {unordered_map<TString, TNSRef<NSImage, void>, std::__1::hash<TString>, std::__1::equal_to<TString>, std::__1::allocator<std::__1::pair<const TString, TNSRef<NSImage, void> > > >="__table_"{__hash_table<std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, std::__1::__unordered_map_hasher<TString, std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, std::__1::hash<TString>, true>, std::__1::__unordered_map_equal<TString, std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, std::__1::equal_to<TString>, true>, std::__1::allocator<std::__1::__hash_value_type<TString, TNSRef<NSImage, void> > > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TString, std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, std::__1::hash<TString>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TString, std::__1::__hash_value_type<TString, TNSRef<NSImage, void> >, std::__1::equal_to<TString>, true> >="__value_"f}}} _badgeIDImages;
    {unordered_map<TString, TString, std::__1::hash<TString>, std::__1::equal_to<TString>, std::__1::allocator<std::__1::pair<const TString, TString> > >="__table_"{__hash_table<std::__1::__hash_value_type<TString, TString>, std::__1::__unordered_map_hasher<TString, std::__1::__hash_value_type<TString, TString>, std::__1::hash<TString>, true>, std::__1::__unordered_map_equal<TString, std::__1::__hash_value_type<TString, TString>, std::__1::equal_to<TString>, true>, std::__1::allocator<std::__1::__hash_value_type<TString, TString> > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TString>, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TString>, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TString>, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TString>, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TString>, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TString>, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TString>, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TString>, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TString, TString>, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TString>, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TString>, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TString, std::__1::__hash_value_type<TString, TString>, std::__1::hash<TString>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TString, std::__1::__hash_value_type<TString, TString>, std::__1::equal_to<TString>, true> >="__value_"f}}} _badgeIDLabels;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _toolbarItemName;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _toolbarToolTip;
    {TNSRef<NSData, void>="fRef"@"NSData"} _toolbarImageData;
    B _toolbarImageIsTemplate;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _interestedRoots;
    {vector<TNSRef<NSURL, void>, std::__1::allocator<TNSRef<NSURL, void> > >="__begin_"^{TNSRef<NSURL, void>}"__end_"^{TNSRef<NSURL, void>}"__end_cap_"{__compressed_pair<TNSRef<NSURL, void> *, std::__1::allocator<TNSRef<NSURL, void> > >="__value_"^{TNSRef<NSURL, void>}}} _unresolvedRoots;
    {unordered_map<TFENode, TString, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TString> > >="__table_"{__hash_table<std::__1::__hash_value_type<TFENode, TString>, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, TString>, std::__1::hash<TFENode>, true>, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, TString>, std::__1::equal_to<TFENode>, true>, std::__1::allocator<std::__1::__hash_value_type<TFENode, TString> > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TString>, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TString>, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TString>, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TString>, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TString>, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TString>, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TString>, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TString>, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TString>, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TString>, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TString>, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, TString>, std::__1::hash<TFENode>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, TString>, std::__1::equal_to<TFENode>, true> >="__value_"f}}} _nodeToBadgeIDMap;
    B _fetchedContainingAppIcon;
    {TIconRef="fIconRef"{TRef<OpaqueIconRef *, TRetainReleasePolicy<IconRef> >="fRef"^{OpaqueIconRef}}} _containingAppIcon;
    B _finishedRegisteringInterestedURLs;
    @ _requestIdentifier;
    @"NSDictionary" _toolbarItemDictionary;
}

@property (T@"NSExtension",&,N,V_extension) extension;
@property (T@,&,N,V_requestIdentifier) requestIdentifier;
@property (T@"NSDictionary",C,N,V_toolbarItemDictionary) toolbarItemDictionary;
@property (TB,N,V_finishedRegisteringInterestedURLs) finishedRegisteringInterestedURLs;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FIFinderSyncExtensionHost_Badging _extensionAuxiliaryHostProtocol];
+[FIFinderSyncExtensionHost_Badging _extensionAuxiliaryVendorProtocol];

/* instance methods */
-[FIFinderSyncExtensionHost_Badging remote];
-[FIFinderSyncExtensionHost_Badging registerForDirectoryAtURL:];
-[FIFinderSyncExtensionHost_Badging unregisterForDirectoryAtURL:];
-[FIFinderSyncExtensionHost_Badging arrayOfInterestedURLStrings];
-[FIFinderSyncExtensionHost_Badging setBadgeImageDictionary:label:forIdentifier:];
-[FIFinderSyncExtensionHost_Badging setBadgeIdentifiersForURLs:];
-[FIFinderSyncExtensionHost_Badging configureFromAttributes];
-[FIFinderSyncExtensionHost_Badging tearDownWhileLocked];
-[FIFinderSyncExtensionHost_Badging dealloc];
-[FIFinderSyncExtensionHost_Badging setToolbarItemName:imageData:isTemplate:toolTip:];
-[FIFinderSyncExtensionHost_Badging toolbarItemName];
-[FIFinderSyncExtensionHost_Badging toolbarImageData];
-[FIFinderSyncExtensionHost_Badging toolbarToolTip];
-[FIFinderSyncExtensionHost_Badging imageForToolbarItem];
-[FIFinderSyncExtensionHost_Badging registerInterestInContainer:];
-[FIFinderSyncExtensionHost_Badging finishedRegisteringInterestInContainers];
-[FIFinderSyncExtensionHost_Badging allowedToRegisterForContainer:];
-[FIFinderSyncExtensionHost_Badging registerFutureInterestInDirectoryURL:];
-[FIFinderSyncExtensionHost_Badging checkUnresolvedRootsAsync];
-[FIFinderSyncExtensionHost_Badging managesNodes:target:];
-[FIFinderSyncExtensionHost_Badging interestedInNode:];
-[FIFinderSyncExtensionHost_Badging badgeIdentifierForNode:];
-[FIFinderSyncExtensionHost_Badging updatedBadgeForNode:];
-[FIFinderSyncExtensionHost_Badging updateSidebarIconForNode:];
-[FIFinderSyncExtensionHost_Badging badgeImageForIdentifier:];
-[FIFinderSyncExtensionHost_Badging badgeLabelForIdentifier:];
-[FIFinderSyncExtensionHost_Badging sidebarIconForFolder:];
-[FIFinderSyncExtensionHost_Badging containingAppIcon];
-[FIFinderSyncExtensionHost_Badging setContainingAppIcon:];
-[FIFinderSyncExtensionHost_Badging openContainer:];
-[FIFinderSyncExtensionHost_Badging closeContainer:];
-[FIFinderSyncExtensionHost_Badging menuNeedsUpdate:];
-[FIFinderSyncExtensionHost_Badging executePlugInCommand:];
-[FIFinderSyncExtensionHost_Badging replyWithMessageInterfaceNames:forURL:];
-[FIFinderSyncExtensionHost_Badging extension];
-[FIFinderSyncExtensionHost_Badging setExtension:];
-[FIFinderSyncExtensionHost_Badging requestIdentifier];
-[FIFinderSyncExtensionHost_Badging setRequestIdentifier:];
-[FIFinderSyncExtensionHost_Badging toolbarItemDictionary];
-[FIFinderSyncExtensionHost_Badging setToolbarItemDictionary:];
-[FIFinderSyncExtensionHost_Badging finishedRegisteringInterestedURLs];
-[FIFinderSyncExtensionHost_Badging setFinishedRegisteringInterestedURLs:];

@end

@interface FIFinderView : NSView {
    /* instance variables */
    @"<FIFinderViewDelegate>" _delegate;
    @ _controller;
    @ _reserved;
    B _downloadsUbiquitousContents;
    B _animatingCollapse;
    @"NSLayoutConstraint" _gutsBottomConstraint;
    @"NSLayoutConstraint" _gutsWidthConstraint;
    @"NSArray" _collapseAnimationConstraints;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _windowDidBecomeKeyObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _windowWillOrderOnScreenObserver;
}

@property (T@"FIFinderViewGutsController",&,N,V_controller) controller;
@property (TB,V_animatingCollapse) animatingCollapse;
@property (T@"NSLayoutConstraint",&,N,V_gutsBottomConstraint) gutsBottomConstraint;
@property (T@"NSLayoutConstraint",&,N,V_gutsWidthConstraint) gutsWidthConstraint;
@property (T@"NSArray",&,N,V_collapseAnimationConstraints) collapseAnimationConstraints;
@property (Tc) treatsFilePackagesAsDirectories;
@property (Tc) showsHiddenFiles;
@property (Tc) resolvesAliases;
@property (Tc) canClickDisabledFiles;
@property (Tc) allowsExpandingMultipleDirectories;
@property (Tc,D) allowsMultipleSelection;
@property (Tc,D) isSavePanel;
@property (Tc,D) showsNewDocumentButton;
@property (Tc,D) offersHideExtension;
@property (Tc,D) hideExtension;
@property (T{CGSize=dd},R) minimumViewSize;
@property (T@"<FIFinderViewDelegate>",W,D) delegate;
@property (TB,N,V_downloadsUbiquitousContents) downloadsUbiquitousContents;
@property (T@"NSURL",&) directoryURL;
@property (T@"NSURL",&) rootDirectoryURL;
@property (Ti) viewStyle;
@property (Td,R) sidebarWidth;
@property (T@"NSArray",C) selectedURLs;
@property (T@"NSArray",R) selectedRawURLs;
@property (Tc,D) hidesSharedSection;

/* class methods */
+[FIFinderView checkForLeaksAfterCloseAll];

/* instance methods */
-[FIFinderView _commonFinderViewInit:];
-[FIFinderView dealloc];
-[FIFinderView initWithFrame:];
-[FIFinderView initWithFrame:options:];
-[FIFinderView initWithCoder:];
-[FIFinderView delegate];
-[FIFinderView setDelegate:];
-[FIFinderView activeContainer];
-[FIFinderView minimumViewSize];
-[FIFinderView ourWindowDidBecomeKey];
-[FIFinderView ourWindowWillOrderOnScreen];
-[FIFinderView windowOrderedIn];
-[FIFinderView windowOrderedOut];
-[FIFinderView viewDidMoveToWindow];
-[FIFinderView viewWillMoveToWindow:];
-[FIFinderView setExpanded:];
-[FIFinderView prepForAnimatedTransition:];
-[FIFinderView finishAnimation:];
-[FIFinderView locationAreaLeadingLayoutAnchor];
-[FIFinderView locationAreaTrailingLayoutAnchor];
-[FIFinderView whereLabelLeadingLayoutAnchor];
-[FIFinderView whereLabelTrailingLayoutAnchor];
-[FIFinderView setTopAccessory:];
-[FIFinderView directoryURL];
-[FIFinderView setDirectoryURL:];
-[FIFinderView rootDirectoryURL];
-[FIFinderView setRootDirectoryURL:];
-[FIFinderView setViewStyle:];
-[FIFinderView viewStyle];
-[FIFinderView sidebarWidth];
-[FIFinderView treatsFilePackagesAsDirectories];
-[FIFinderView setTreatsFilePackagesAsDirectories:];
-[FIFinderView showsHiddenFiles];
-[FIFinderView setShowsHiddenFiles:];
-[FIFinderView resolvesAliases];
-[FIFinderView setResolvesAliases:];
-[FIFinderView canClickDisabledFiles];
-[FIFinderView setCanClickDisabledFiles:];
-[FIFinderView allowsExpandingMultipleDirectories];
-[FIFinderView setAllowsExpandingMultipleDirectories:];
-[FIFinderView selectedURLs];
-[FIFinderView setSelectedURLs:];
-[FIFinderView selectedRawURLs];
-[FIFinderView makeNewFolderForSavePanel:];
-[FIFinderView canCreateNewFolder];
-[FIFinderView canCreateNewFolderWithReplyBlock:];
-[FIFinderView canSaveNewDocument];
-[FIFinderView isNewFolderDialogRunning];
-[FIFinderView refreshContents];
-[FIFinderView performKeyEquivalent:];
-[FIFinderView sidebarContainsURL:];
-[FIFinderView selectFirstKeyView];
-[FIFinderView setHidesSharedSection:];
-[FIFinderView hidesSharedSection];
-[FIFinderView setAllowsMultipleSelection:];
-[FIFinderView allowsMultipleSelection];
-[FIFinderView setIsSavePanel:];
-[FIFinderView isSavePanel];
-[FIFinderView setShowsNewDocumentButton:];
-[FIFinderView showsNewDocumentButton];
-[FIFinderView setOffersHideExtension:];
-[FIFinderView offersHideExtension];
-[FIFinderView setHideExtension:];
-[FIFinderView hideExtension];
-[FIFinderView showGotoWithInitialFilename:];
-[FIFinderView documentsDirectoryURL];
-[FIFinderView disableHistoryAndDoWork:];
-[FIFinderView selectedSeamlessOpenerPreviewItems];
-[FIFinderView seamlessOpener:sourceFrameOnScreenForPreviewItem:];
-[FIFinderView seamlessOpener:transitionImageForPreviewItem:contentRect:];
-[FIFinderView hidePreviewPanelIfNecessary];
-[FIFinderView acceptsPreviewPanelControl:];
-[FIFinderView beginPreviewPanelControl:];
-[FIFinderView endPreviewPanelControl:];
-[FIFinderView setMediaBrowserShownTypes:];
-[FIFinderView cacheShareButton:];
-[FIFinderView shouldEnableShareButton];
-[FIFinderView cacheTagsButton:];
-[FIFinderView shouldEnableTagsButton];
-[FIFinderView hasCollapseButton];
-[FIFinderView fauxToolbarHeightForAppCentric:runningAsAService:];
-[FIFinderView startDownloadingSelectedItemsIfNecessary];
-[FIFinderView controller];
-[FIFinderView setController:];
-[FIFinderView downloadsUbiquitousContents];
-[FIFinderView setDownloadsUbiquitousContents:];
-[FIFinderView gutsBottomConstraint];
-[FIFinderView setGutsBottomConstraint:];
-[FIFinderView animatingCollapse];
-[FIFinderView setAnimatingCollapse:];
-[FIFinderView gutsWidthConstraint];
-[FIFinderView setGutsWidthConstraint:];
-[FIFinderView collapseAnimationConstraints];
-[FIFinderView setCollapseAnimationConstraints:];

@end

@interface FIFinderViewAppCentricGutsController : FIFinderViewGutsController {
    /* instance variables */
    d _backForwardLeadingConstant;
    B _showBackForward;
    B _showingAllTopBarItems;
}

/* instance methods */
-[FIFinderViewAppCentricGutsController viewLoaded];
-[FIFinderViewAppCentricGutsController dealloc];
-[FIFinderViewAppCentricGutsController performKeyEquivalent:];
-[FIFinderViewAppCentricGutsController iCloudModeChanged];
-[FIFinderViewAppCentricGutsController browserContainerClass];
-[FIFinderViewAppCentricGutsController _initialTargetNode];
-[FIFinderViewAppCentricGutsController prepareToShow];
-[FIFinderViewAppCentricGutsController prepareToHide];
-[FIFinderViewAppCentricGutsController setIsSavePanel:];
-[FIFinderViewAppCentricGutsController updateICloudButtonImage];
-[FIFinderViewAppCentricGutsController userSearchTarget];
-[FIFinderViewAppCentricGutsController configureWindowForContentChange];
-[FIFinderViewAppCentricGutsController configureCustomAccessibilityDescription:forSegmentedControl:];
-[FIFinderViewAppCentricGutsController containerContentChanged:];
-[FIFinderViewAppCentricGutsController adjustBackForwardSegments];
-[FIFinderViewAppCentricGutsController registerForUbiquityStatus];
-[FIFinderViewAppCentricGutsController unregisterForUbiquityStatus];
-[FIFinderViewAppCentricGutsController hasUbiquityError];
-[FIFinderViewAppCentricGutsController updateUbiquityStatus];
-[FIFinderViewAppCentricGutsController showUbiquityStatus];
-[FIFinderViewAppCentricGutsController shouldEnableShareButton];
-[FIFinderViewAppCentricGutsController cacheTagsButton:];
-[FIFinderViewAppCentricGutsController cacheShareButton:];
-[FIFinderViewAppCentricGutsController sidebarInitiallyVisible];

@end

@interface FIFinderViewGutsController : FI_TViewController <FILocationPopUpDelegate, NSMenuDelegate, BrowserContainerTargeting, BrowserContainerSearching, BrowserContainerDelegate> {
    /* instance variables */
    @"NSView" _topBar;
    @"NSBox" _horizontalLineAtTop;
    @"NSSearchField" _searchField;
    @"NSSegmentedControl" _backForward;
    @"FI_TArrangeBySegmentedControl" _arrangeView;
    @"NSSegmentedControl" _newFolderView;
    @"FILocationPopUp" _locationPopUp;
    @"NSButton" _collapsePanelButton;
    @"NSTextField" _whereLabel;
    @"NSView" _toolbarButtonArea;
    @"NSVisualEffectView" _visualEffectView;
    @"NSView" _topAccessoryContainerView;
    @"NSLayoutConstraint" _topAccessoryContainerCollapsingConstraint;
    {TNSRef<NSView, void>="fRef"@"NSView"} _topAccessory;
    {TNSRef<FITopBarTitlebarAccessoryViewController, void>="fRef"@"FITopBarTitlebarAccessoryViewController"} _topBarTitlebarAccessoryViewController;
    @"FI_TBrowserContentViewController" _contentViewController;
    @"FIContainerController" _activeContainer;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _activeContainerBinder;
    @"NSBox" _topMarginSeparator;
    @"NSLayoutConstraint" _locationPopupCenteringConstraint;
    @"NSLayoutConstraint" _topContentAreaConstraint;
    @"NSLayoutConstraint" _backForwardWidthConstraint;
    @"NSLayoutConstraint" _backForwardLeadingConstraint;
    @"FI_TView" _popoverView;
    B _showing;
    @"FIFinderView" _finderView;
    {TNSRef<FI_NewFolderController, void>="fRef"@"FI_NewFolderController"} _newFolderController;
    {list<TNSRef<NSURL, void>, std::__1::allocator<TNSRef<NSURL, void> > >="__end_"{__list_node_base<TNSRef<NSURL, void>, void *>="__prev_"^{__list_node_base<TNSRef<NSURL, void>, void *>}"__next_"^{__list_node_base<TNSRef<NSURL, void>, void *>}}"__size_alloc_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__list_node<TNSRef<NSURL, void>, void *> > >="__value_"Q}} _pendingTargetURLQueue;
    {TNSRef<NSURL, void>="fRef"@"NSURL"} _lastTargetedURL;
    B _forcedReloadIsPending;
    {TNSRef<NSArray, void>="fRef"@"NSArray"} _pendingSelectedURLs;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _targetPath;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _pendingSelectionToOpen;
    Q _mediaBrowserShownTypes;
    B _pendingSelectFirstKeyView;
    B _expanded;
    B _isPopulationInProgress;
    {TNSRef<FIArrangeByMenuController, void>="fRef"@"FIArrangeByMenuController"} _arrangeByMenuController;
    i _pendingViewStyle;
    i _previousViewStyle;
    B _treatsFilePackagesAsDirectories;
    B _resolvesAliases;
    B _canClickDisabledFiles;
    B _allowsExpandingMultipleDirectories;
    B _updatingTargetPath;
    B _allowsMultipleSelection;
    B _alreadySetIsSavePanel;
    B _isSavePanel;
    B _enableAppCentricFeatures;
    B _showsNewDocumentButton;
    B _binding;
    B _inDelegateCallback;
    B _offersHideExtension;
    B _hideExtension;
    {TNSWeakPtr<FI_TRunAfterHelper, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _deferredRetargetAndReloadToken;
    {TNSWeakPtr<FI_TRunAfterHelper, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _handleInitialTargetingToken;
    {TNSWeakPtr<FI_TRunAfterHelper, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _historyBeginsNowToken;
    {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} _enableStatesCacheLock;
    q _enableStatesGenerationCount;
    {map<TFENode, TriStateBool, std::__1::less<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TriStateBool> > >="__tree_"{__tree<std::__1::__value_type<TFENode, TriStateBool>, std::__1::__map_value_compare<TFENode, std::__1::__value_type<TFENode, TriStateBool>, std::__1::less<TFENode>, true>, std::__1::allocator<std::__1::__value_type<TFENode, TriStateBool> > >="__begin_node_"^{__tree_end_node<std::__1::__tree_node_base<void *> *>}"__pair1_"{__compressed_pair<std::__1::__tree_end_node<std::__1::__tree_node_base<void *> *>, std::__1::allocator<std::__1::__tree_node<std::__1::__value_type<TFENode, TriStateBool>, void *> > >="__value_"{__tree_end_node<std::__1::__tree_node_base<void *> *>="__left_"^{__tree_node_base<void *>}}}"__pair3_"{__compressed_pair<unsigned long, std::__1::__map_value_compare<TFENode, std::__1::__value_type<TFENode, TriStateBool>, std::__1::less<TFENode>, true> >="__value_"Q}}} _enableStatesCache;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _nodeDidResolveObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _windowWillStartLiveResizeObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _windowDidEndLiveResizeObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _windowDidLiveResizeObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _ubiquityIdentityChangedObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _urlResolutionCompletedObserver;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _isPopulationInProgressBinder;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _arrangeByMenuBinder;
    {TNSRef<FI_TContainerLayoutManager, void>="fRef"@"FI_TContainerLayoutManager"} _containerLayoutManager;
}

@property (T@"FIContainerController",&,N,V_activeContainer) activeContainer;
@property (T@"FIFinderView",N,V_finderView) finderView;
@property (T@"NSArray",C,D,N) selectedURLs;
@property (T@"NSArray",R,D,N) selectedRawURLs;
@property (TB,N,V_binding) binding;
@property (Ti,N,V_pendingViewStyle) pendingViewStyle;
@property (Ti,N,V_previousViewStyle) previousViewStyle;
@property (TB,R,N,V_forcedReloadIsPending) forcedReloadIsPending;
@property (TB,R,N,V_expanded) expanded;
@property (TB,R,N,V_showing) showing;
@property (TB,R,N,V_isPopulationInProgress) isPopulationInProgress;
@property (TB,N,V_allowsMultipleSelection) allowsMultipleSelection;
@property (TB,N,V_isSavePanel) isSavePanel;
@property (TB,N,V_enableAppCentricFeatures) enableAppCentricFeatures;
@property (TB,D,N) showsNewDocumentButton;
@property (TB,R,N) downloadsUbiquitousContents;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FIFinderViewGutsController initializeCounted];
+[FIFinderViewGutsController finalizeCounted];
+[FIFinderViewGutsController watchForApplicationTermination];
+[FIFinderViewGutsController windowIsSavePanel:];
+[FIFinderViewGutsController fallbackTargetNode];
+[FIFinderViewGutsController keyPathsForValuesAffectingValueForKey:];
+[FIFinderViewGutsController shouldForwardSelectorToContainer:];
+[FIFinderViewGutsController instanceMethodSignatureForSelector:];

/* instance methods */
-[FIFinderViewGutsController activeContainer];
-[FIFinderViewGutsController activeBrowserViewController];
-[FIFinderViewGutsController windowNumber];
-[FIFinderViewGutsController downloadsUbiquitousContents];
-[FIFinderViewGutsController forceContainerToExist];
-[FIFinderViewGutsController _initialTargetNode];
-[FIFinderViewGutsController setInitialTargetWithOptions:];
-[FIFinderViewGutsController nibName];
-[FIFinderViewGutsController initWithView:];
-[FIFinderViewGutsController initCommon];
-[FIFinderViewGutsController viewLoaded];
-[FIFinderViewGutsController sidebarInitiallyVisible];
-[FIFinderViewGutsController shouldShowRecents];
-[FIFinderViewGutsController setIsSavePanel:];
-[FIFinderViewGutsController showsNewDocumentButton];
-[FIFinderViewGutsController setShowsNewDocumentButton:];
-[FIFinderViewGutsController makeTargetPathValid];
-[FIFinderViewGutsController setExpanded:];
-[FIFinderViewGutsController anchorForCurrentBottom];
-[FIFinderViewGutsController locationAreaLeadingLayoutAnchor];
-[FIFinderViewGutsController locationAreaTrailingLayoutAnchor];
-[FIFinderViewGutsController whereLabelLeadingLayoutAnchor];
-[FIFinderViewGutsController whereLabelTrailingLayoutAnchor];
-[FIFinderViewGutsController setTopAccessory:];
-[FIFinderViewGutsController prepareToShow];
-[FIFinderViewGutsController prepareToHide];
-[FIFinderViewGutsController windowWillOrderOnScreen];
-[FIFinderViewGutsController windowOrderedIn];
-[FIFinderViewGutsController windowOrderedOut];
-[FIFinderViewGutsController viewDidMoveToWindow];
-[FIFinderViewGutsController aboutToDestroyBrowserView];
-[FIFinderViewGutsController dealloc];
-[FIFinderViewGutsController window];
-[FIFinderViewGutsController _searchFieldCancelButton:];
-[FIFinderViewGutsController _replaceUnresolvedTarget:withTarget:];
-[FIFinderViewGutsController _didResolveNodeNotification:];
-[FIFinderViewGutsController targetNode];
-[FIFinderViewGutsController targetPath];
-[FIFinderViewGutsController fileURLOrNil:];
-[FIFinderViewGutsController targetingICloud];
-[FIFinderViewGutsController ubiquityIdentityChanged];
-[FIFinderViewGutsController selectedURLsCanIncludeItemsNeedingDownload];
-[FIFinderViewGutsController selectedURLs];
-[FIFinderViewGutsController selectedRawURLs];
-[FIFinderViewGutsController startDownloadingSelectedItemsIfNecessary];
-[FIFinderViewGutsController _canSelectURL:];
-[FIFinderViewGutsController setSelectedURLs:];
-[FIFinderViewGutsController _goUpToParentFolder];
-[FIFinderViewGutsController _goIntoSelectedFolder];
-[FIFinderViewGutsController _delegateHandleOpenSelection];
-[FIFinderViewGutsController openPendingSelectionIfPossible];
-[FIFinderViewGutsController openSelection];
-[FIFinderViewGutsController allSelectedItemsAreDownloadedIfNeeded];
-[FIFinderViewGutsController didChangeTarget];
-[FIFinderViewGutsController didChangeSelection];
-[FIFinderViewGutsController target];
-[FIFinderViewGutsController openLocation:origin:];
-[FIFinderViewGutsController _quickFollowAliasChainForNode:];
-[FIFinderViewGutsController nodeIsDimmed:];
-[FIFinderViewGutsController urlIsDimmed:];
-[FIFinderViewGutsController containerIsCompatibleWithSavePanel:];
-[FIFinderViewGutsController invalidateEnableStates];
-[FIFinderViewGutsController cachedEnableStateForNode:result:];
-[FIFinderViewGutsController shouldRequestEnableStatesAsync];
-[FIFinderViewGutsController requestEnableStateForNodes:];
-[FIFinderViewGutsController panelDisableNode:];
-[FIFinderViewGutsController canSelectNode:];
-[FIFinderViewGutsController tellDelegatePopulationInProgress:];
-[FIFinderViewGutsController setIsPopulationInProgress:];
-[FIFinderViewGutsController fauxToolbarHeightForAppCentric:runningAsAService:];
-[FIFinderViewGutsController setTargetNode:];
-[FIFinderViewGutsController transformedTarget:];
-[FIFinderViewGutsController setTargetNode:withViewStyle:];
-[FIFinderViewGutsController _convertViewStyle:forTargetPath:];
-[FIFinderViewGutsController browserContainerClass];
-[FIFinderViewGutsController _internalSetTargetPath:withViewStyle:];
-[FIFinderViewGutsController historyBeginsNow];
-[FIFinderViewGutsController setTargetPath:withViewStyle:];
-[FIFinderViewGutsController adjustBackForwardSegments];
-[FIFinderViewGutsController contentFlowsUnderToolbar];
-[FIFinderViewGutsController configureVisualEffectView];
-[FIFinderViewGutsController viewDidAppear];
-[FIFinderViewGutsController adjustArrangeMenuIcon];
-[FIFinderViewGutsController adjustTopBar];
-[FIFinderViewGutsController topBar];
-[FIFinderViewGutsController backForwardClicked:];
-[FIFinderViewGutsController _notifyDelegateViewStyleChanged];
-[FIFinderViewGutsController viewSwitcherEnabled];
-[FIFinderViewGutsController arrangeByEnabled];
-[FIFinderViewGutsController _changeMediaBrowserTypeTo:];
-[FIFinderViewGutsController viewStyle];
-[FIFinderViewGutsController deferredRetargetAndReloadForNode:];
-[FIFinderViewGutsController deferredRetargetAndReload];
-[FIFinderViewGutsController handleInitialTargeting];
-[FIFinderViewGutsController urlResolutionCompleted:];
-[FIFinderViewGutsController reloadView];
-[FIFinderViewGutsController viewWillAppear];
-[FIFinderViewGutsController setDirectoryURL:];
-[FIFinderViewGutsController setRootDirectoryURL:];
-[FIFinderViewGutsController directoryURL];
-[FIFinderViewGutsController rootDirectoryURL];
-[FIFinderViewGutsController showsHiddenFiles];
-[FIFinderViewGutsController setShowsHiddenFiles:];
-[FIFinderViewGutsController treatsFilePackagesAsDirectories];
-[FIFinderViewGutsController setTreatsFilePackagesAsDirectories:];
-[FIFinderViewGutsController resolvesAliases];
-[FIFinderViewGutsController setResolvesAliases:];
-[FIFinderViewGutsController canClickDisabledFiles];
-[FIFinderViewGutsController setCanClickDisabledFiles:];
-[FIFinderViewGutsController canClickDimmedNodes];
-[FIFinderViewGutsController clickedOnDisabledNode:];
-[FIFinderViewGutsController allowsExpandingMultipleDirectories];
-[FIFinderViewGutsController setAllowsExpandingMultipleDirectories:];
-[FIFinderViewGutsController setHidesSharedItems:];
-[FIFinderViewGutsController hidesSharedSharedItems];
-[FIFinderViewGutsController offersHideExtension];
-[FIFinderViewGutsController setOffersHideExtension:];
-[FIFinderViewGutsController hideExtension];
-[FIFinderViewGutsController setHideExtension:];
-[FIFinderViewGutsController userToggledHideExtension];
-[FIFinderViewGutsController cmdCollapsePanel:];
-[FIFinderViewGutsController cmdNewFolderInSavePanel:];
-[FIFinderViewGutsController makeNewFolderForSavePanel:];
-[FIFinderViewGutsController canCreateNewFolder];
-[FIFinderViewGutsController canSaveNewDocument];
-[FIFinderViewGutsController isNewFolderDialogRunning];
-[FIFinderViewGutsController refreshContents];
-[FIFinderViewGutsController sidebarContainsURL:];
-[FIFinderViewGutsController selectFirstKeyView];
-[FIFinderViewGutsController appCustomMenuItemsForNodes:];
-[FIFinderViewGutsController forwardingTargetForSelector:];
-[FIFinderViewGutsController respondsToSelector:];
-[FIFinderViewGutsController validateMenuItem:];
-[FIFinderViewGutsController containerValidateToolbarItem:];
-[FIFinderViewGutsController performKeyEquivalent:];
-[FIFinderViewGutsController saveQuery:];
-[FIFinderViewGutsController _windowWillStartLiveResize:];
-[FIFinderViewGutsController _windowDidEndLiveResize:];
-[FIFinderViewGutsController _windowDidResize];
-[FIFinderViewGutsController searchFieldCancel];
-[FIFinderViewGutsController inBrowseMode];
-[FIFinderViewGutsController configureWindowForContentChange];
-[FIFinderViewGutsController searchTextChanged:];
-[FIFinderViewGutsController copySearchFieldFromOther:];
-[FIFinderViewGutsController finderLocationPopUp:didChangeToDirectoryURL:];
-[FIFinderViewGutsController finderLocationPopUpRequestRecentPlaces:];
-[FIFinderViewGutsController finderLocationPopUpWantsSidebarMenuItem:];
-[FIFinderViewGutsController finderLocationPopUpSidebarIsShowing:];
-[FIFinderViewGutsController cmdToggleFinderKitSidebar:];
-[FIFinderViewGutsController extensionForPanel:];
-[FIFinderViewGutsController finderLocationPopUpWillDisplay:];
-[FIFinderViewGutsController _delegateConfigureForGotoWithFilename:];
-[FIFinderViewGutsController showGotoWithInitialFilename:];
-[FIFinderViewGutsController defaultDirectoryURL];
-[FIFinderViewGutsController disableHistoryAndDoWork:];
-[FIFinderViewGutsController selectedSeamlessOpenerPreviewItems];
-[FIFinderViewGutsController seamlessOpener:sourceFrameOnScreenForPreviewItem:];
-[FIFinderViewGutsController seamlessOpener:transitionImageForPreviewItem:contentRect:];
-[FIFinderViewGutsController previewPanel:shouldShowOpenButtonForItem:];
-[FIFinderViewGutsController setMediaBrowserShownTypes:];
-[FIFinderViewGutsController cacheShareButton:];
-[FIFinderViewGutsController shareWithSharingService:];
-[FIFinderViewGutsController shouldEnableShareButton];
-[FIFinderViewGutsController cacheTagsButton:];
-[FIFinderViewGutsController cmdEditTagsInOpenPanel:];
-[FIFinderViewGutsController shouldEnableTagsButton];
-[FIFinderViewGutsController canBrowseNode:];
-[FIFinderViewGutsController allowsBrowsingPackages];
-[FIFinderViewGutsController shouldTypeSelectForEvent:withCurrentSearchString:];
-[FIFinderViewGutsController openQuickLookNode:];
-[FIFinderViewGutsController quickLookShouldShowOpenButtonForNode:];
-[FIFinderViewGutsController shouldShowPathBarForTarget:];
-[FIFinderViewGutsController containerViewStyleChanged:];
-[FIFinderViewGutsController containerTargetWillChange:];
-[FIFinderViewGutsController containerTargetDidChange:];
-[FIFinderViewGutsController containerHistoryDidChange:];
-[FIFinderViewGutsController container:adjustProposedTargetPath:];
-[FIFinderViewGutsController containerForgetSpringState:];
-[FIFinderViewGutsController containerQuerySearchUTIs:];
-[FIFinderViewGutsController toolbarSearchFieldIsVisible];
-[FIFinderViewGutsController toolbarSearchField];
-[FIFinderViewGutsController toolbarMakeSearchFieldFirstResponder];
-[FIFinderViewGutsController toolbarHistorySearchTemplate];
-[FIFinderViewGutsController searchDidBeginWithScopes:selectedScopeIndex:];
-[FIFinderViewGutsController searchWasChanged];
-[FIFinderViewGutsController windowState];
-[FIFinderViewGutsController containerWindowState:];
-[FIFinderViewGutsController containerInBrowseMode:];
-[FIFinderViewGutsController containerSelectionChanged:];
-[FIFinderViewGutsController containerContentChanged:];
-[FIFinderViewGutsController containerWindowDidChange:];
-[FIFinderViewGutsController containerConnectBackupDelegate:];
-[FIFinderViewGutsController containerCloseContainer:];
-[FIFinderViewGutsController browserViewContainerControllerForContainer:];
-[FIFinderViewGutsController finderView];
-[FIFinderViewGutsController setFinderView:];
-[FIFinderViewGutsController setActiveContainer:];
-[FIFinderViewGutsController binding];
-[FIFinderViewGutsController setBinding:];
-[FIFinderViewGutsController pendingViewStyle];
-[FIFinderViewGutsController setPendingViewStyle:];
-[FIFinderViewGutsController previousViewStyle];
-[FIFinderViewGutsController setPreviousViewStyle:];
-[FIFinderViewGutsController allowsMultipleSelection];
-[FIFinderViewGutsController setAllowsMultipleSelection:];
-[FIFinderViewGutsController isSavePanel];
-[FIFinderViewGutsController enableAppCentricFeatures];
-[FIFinderViewGutsController setEnableAppCentricFeatures:];
-[FIFinderViewGutsController forcedReloadIsPending];
-[FIFinderViewGutsController expanded];
-[FIFinderViewGutsController showing];
-[FIFinderViewGutsController isPopulationInProgress];

@end

@interface FIIconHeaderView : NSView <NSCollectionViewSectionHeaderView, NSCollectionViewSectionHeaderViewPrivate> {
    /* instance variables */
    {TNSRef<FI_TIconCollectionGroupHeaderView, void>="fRef"@"FI_TIconCollectionGroupHeaderView"} _headerView;
}

@property (T@"NSString",C,D) titleStr;
@property (TQ,D) itemCount;
@property (Tc,D,GisCollapsed) collapsed;
@property (Tc,D,GisCollapseButtonHidden) collapseButtonHidden;
@property (Tc,GisCollapseButtonHiddenManually) collapseButtonHiddenManually;
@property (Tc,D,GisFloating) floating;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;
@property (T@"NSString",C) identifier;
@property (T@"NSButton",W) sectionCollapseButton;

/* instance methods */
-[FIIconHeaderView initWithCoder:];
-[FIIconHeaderView initWithFrame:];
-[FIIconHeaderView initCommon];
-[FIIconHeaderView isFlipped];
-[FIIconHeaderView wantsUpdateLayer];
-[FIIconHeaderView titleStr];
-[FIIconHeaderView setTitleStr:];
-[FIIconHeaderView itemCount];
-[FIIconHeaderView setItemCount:];
-[FIIconHeaderView isCollapsed];
-[FIIconHeaderView setCollapsed:];
-[FIIconHeaderView isCollapseButtonHidden];
-[FIIconHeaderView setCollapseButtonHidden:];
-[FIIconHeaderView isCollapseButtonHiddenManually];
-[FIIconHeaderView setCollapseButtonHiddenManually:];
-[FIIconHeaderView isFloating];
-[FIIconHeaderView setFloating:];
-[FIIconHeaderView sectionCollapseButton];
-[FIIconHeaderView setCollapseButtonPressedBlock:];
-[FIIconHeaderView accessibilityIsIgnored];

@end

@interface FIIconView : NSView {
    /* instance variables */
    {TNSRef<FI_TIconView, void>="fRef"@"FI_TIconView"} _iconView;
}

@property (TB,D,GisTitleEnabled) titleEnabled;
@property (T{CGSize=dd}) iconImageSize;
@property (T@"NSImage",C,D) iconImage;
@property (T@"NSString",C,D) titleStr;
@property (Td,D) titleFontSize;
@property (T@"NSColor",C,D) titleFontColor;
@property (Tc,GisTitleOnBottom) titleOnBottom;
@property (T@"NSString",C,D) subtitleStr;
@property (T@"NSColor",C,D) subtitleFontColor;
@property (Tc,D,GisSubtitleEnabled) subtitleEnabled;
@property (TQ,D) gridSpacing;
@property (Tc,D,GisSelected) selected;
@property (Tc,D,GisDropTarget) dropTarget;
@property (Tc,D) useActiveAppearance;

/* class methods */
+[FIIconView idealSizeForTitleFontSize:iconImageSize:gridSpacing:isTitleOnBottom:isSubtitleEnabled:];
+[FIIconView idealSizeForTitleFontSize:iconImageSize:gridSpacing:isTitleOnBottom:isTitleEnabled:isSubtitleEnabled:];

/* instance methods */
-[FIIconView initWithCoder:];
-[FIIconView initWithFrame:];
-[FIIconView initCommon];
-[FIIconView aboutToTearDown];
-[FIIconView isFlipped];
-[FIIconView wantsUpdateLayer];
-[FIIconView iconImageSize];
-[FIIconView setIconImageSize:];
-[FIIconView iconImage];
-[FIIconView setIconImage:];
-[FIIconView isTitleEnabled];
-[FIIconView setTitleEnabled:];
-[FIIconView titleStr];
-[FIIconView setTitleStr:];
-[FIIconView titleFontSize];
-[FIIconView setTitleFontSize:];
-[FIIconView titleFontColor];
-[FIIconView setTitleFontColor:];
-[FIIconView subtitleStr];
-[FIIconView setSubtitleStr:];
-[FIIconView subtitleFontColor];
-[FIIconView setSubtitleFontColor:];
-[FIIconView gridSpacing];
-[FIIconView setGridSpacing:];
-[FIIconView isTitleOnBottom];
-[FIIconView setTitleOnBottom:];
-[FIIconView isSubtitleEnabled];
-[FIIconView setSubtitleEnabled:];
-[FIIconView isSelected];
-[FIIconView setSelected:];
-[FIIconView isDropTarget];
-[FIIconView setDropTarget:];
-[FIIconView useActiveAppearance];
-[FIIconView setUseActiveAppearance:];
-[FIIconView iconFrame];
-[FIIconView titleFrame];
-[FIIconView hitTestInIcon:];
-[FIIconView hitTestInText:];
-[FIIconView hitTestInIconOrText:];
-[FIIconView dragFlockingImageComponents];
-[FIIconView accessibilityIsIgnored];

@end

@interface FILocationMenuFactory : NSObject <TMarkTornDown> {
    /* instance variables */
    {TRef<NSObject<OS_dispatch_queue> *, TRetainReleasePolicy<dispatch_queue_t> >="fRef"@"NSObject<OS_dispatch_queue>"} _queue;
    {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} _lock;
    {TNSWeakPtr<NSPopUpButton, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakPopUpButton;
    {shared_ptr<TIconFetcher>="__ptr_"^{TIconFetcher}"__cntrl_"^{__shared_weak_count}} _iconFetcher;
    {unique_ptr<FIAmbiguousMenuItems, std::__1::default_delete<FIAmbiguousMenuItems> >="__ptr_"{__compressed_pair<FIAmbiguousMenuItems *, std::__1::default_delete<FIAmbiguousMenuItems> >="__value_"^{FIAmbiguousMenuItems}}} _ambiguousMenuItems;
    {FIBuildMenuData="fTargetNode"{TFENode="fNodeRef"^{OpaqueNodeRef}}"fICloudContainer"{TFENode="fNodeRef"^{OpaqueNodeRef}}"fRecentPlacesURLs"{TNSRef<NSArray<NSURL *>, void>="fRef"@"NSArray"}"fWeakMenuItemTarget"{TNSWeakPtr<NSObject<FILocationMenuItemTargetProtocol>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}}"fScaleFactor"d"fIsDarkBackground"B"fIsSavePanel"B"fInMovePanel"B"fIncludeAncestors"B"fShowKeyEquivalents"B"fShowICloud"B"fShowFavorites"B"fShowDevices"B"fSidebarIsHidden"B"fWantsShowHideSidebarSection"B"fShowOtherSection"B} _data;
    Q _generationCount;
    B _tornDown;
}

@property (TB,GisTornDown,V_tornDown) tornDown;
@property (T@"NSPopUpButton",R,W,D) popUpButton;
@property (Tr^{FIBuildMenuData={TFENode=^{OpaqueNodeRef}}{TFENode=^{OpaqueNodeRef}}{TNSRef<NSArray<NSURL *>, void>=@}{TNSWeakPtr<NSObject<FILocationMenuItemTargetProtocol>, void>={TNSRef<NSValue, void>=@}}dBBBBBBBBBBB},R,D) data;
@property (TQ,R,D) generationCount;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FILocationMenuFactory initWithPopUpButton:];
-[FILocationMenuFactory aboutToTearDown];
-[FILocationMenuFactory buildMenu:];
-[FILocationMenuFactory stop];
-[FILocationMenuFactory _stopWhileLocked];
-[FILocationMenuFactory shouldBailOut:];
-[FILocationMenuFactory _shouldBailOutWhileLocked:];
-[FILocationMenuFactory popUpButton];
-[FILocationMenuFactory menu];
-[FILocationMenuFactory data];
-[FILocationMenuFactory generationCount];
-[FILocationMenuFactory imageForNode:data:iconFetcher:];
-[FILocationMenuFactory buildMenuOnQueue:];
-[FILocationMenuFactory addTargetItemsOnQueue:nodesInMenu:data:genCount:];
-[FILocationMenuFactory addICloudSectionOnQueue:nodesInMenu:data:genCount:];
-[FILocationMenuFactory addFavoritesItemsOnQueue:nodesInMenu:data:genCount:];
-[FILocationMenuFactory addDevicesItemsOnQueue:nodesInMenu:data:genCount:];
-[FILocationMenuFactory _addMenuItemsForParentNodeOnQueue:nodesInMenu:data:genCount:parent:sectionTitleKey:];
-[FILocationMenuFactory addRecentPlacesOnQueue:nodesInMenu:data:genCount:];
-[FILocationMenuFactory addOtherSectionOnQueue:data:genCount:];
-[FILocationMenuFactory addShowSidebarSectionOnQueue:data:genCount:];
-[FILocationMenuFactory prefetchIconsOnQueue:nodesInMenu:data:genCount:];
-[FILocationMenuFactory prefetchIconsOnQueue:nodesInMenu:data:];
-[FILocationMenuFactory buildMenuOnMainThread:];
-[FILocationMenuFactory addMenuItemForNodeOnMainThread:];
-[FILocationMenuFactory insertMenuItemForNodeOnMainThread:atIndex:];
-[FILocationMenuFactory addSeparatorAndSectionTitleOnMainThread:];
-[FILocationMenuFactory insertSeparatorAndSectionTitleOnMainThread:atIndex:];
-[FILocationMenuFactory addMenuItemsForCloudMetadataOnMainThread:targetOnly:];
-[FILocationMenuFactory isTornDown];
-[FILocationMenuFactory setTornDown:];

@end

@interface FILocationPopUp : NSPopUpButton {
    /* instance variables */
    @"<FILocationPopUpDelegate>" _delegate;
    @"<FILocationPopUpDelegate>" _weakDelegate;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _targetNode;
    {TNSRef<NSArray<NSURL *>, void>="fRef"@"NSArray"} _ubiquityContainerURLs;
    {?="val"[8I]} _audit_token;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _alternateICloudContainer;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _alternateICloudContainerName;
    B _nodeObserversInitialized;
    B _darkBackground;
    d _scaleFactor;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _iCloudLoginChangeObserver;
    {TNSRef<FILocationMenuFactory, void>="fRef"@"FILocationMenuFactory"} _menuFactory;
    c _shouldShowDevices;
    c _shouldShowFavorites;
    c _shouldShowCloud;
    c _shouldIncludeAncestors;
    c _shouldShowKeyEquivalents;
    c _shouldAllowTargetingCloud;
}

@property (T@"<FILocationPopUpDelegate>",W,D) delegate;
@property (T@"NSURL",&) directoryURL;
@property (Tc,V_shouldIncludeAncestors) shouldIncludeAncestors;
@property (Tc,V_shouldShowDevices) shouldShowDevices;
@property (Tc,V_shouldShowFavorites) shouldShowFavorites;
@property (Tc,V_shouldShowCloud) shouldShowCloud;
@property (Tc,V_shouldAllowTargetingCloud) shouldAllowTargetingCloud;
@property (Tc,V_shouldShowKeyEquivalents) shouldShowKeyEquivalents;
@property (T@"NSArray",C,D) ubiquityContainerURLs;

/* instance methods */
-[FILocationPopUp _commonLocationPopUpInit];
-[FILocationPopUp awakeFromNib];
-[FILocationPopUp viewDidMoveToWindow];
-[FILocationPopUp checkDarkBackground];
-[FILocationPopUp viewDidChangeEffectiveAppearance];
-[FILocationPopUp initWithFrame:];
-[FILocationPopUp initWithCoder:];
-[FILocationPopUp dealloc];
-[FILocationPopUp isSavePanel];
-[FILocationPopUp didChangeTarget:];
-[FILocationPopUp targetNode];
-[FILocationPopUp delegate];
-[FILocationPopUp setDelegate:];
-[FILocationPopUp setTargetNode:];
-[FILocationPopUp directoryURL];
-[FILocationPopUp setDirectoryURL:];
-[FILocationPopUp shouldShowCloud];
-[FILocationPopUp setShouldShowCloud:];
-[FILocationPopUp retargetFromMenuItem:];
-[FILocationPopUp retargetFromCloudMenuItem:];
-[FILocationPopUp otherLocation:];
-[FILocationPopUp recentPlaces];
-[FILocationPopUp inMovePanel];
-[FILocationPopUp ubiquityContainerURLs];
-[FILocationPopUp setUbiquityContainerURLs:];
-[FILocationPopUp setUbiquityContainerURLs:andToken:];
-[FILocationPopUp setAlternateICloudContainer:name:];
-[FILocationPopUp getAlternateICloudContainer:];
-[FILocationPopUp getRequiredICloudContainer:];
-[FILocationPopUp initializeObservers];
-[FILocationPopUp finalizeObservers];
-[FILocationPopUp iCloudContainerToUse];
-[FILocationPopUp wantsShowHideSidebarSection];
-[FILocationPopUp sidebarIsHidden];
-[FILocationPopUp toggleSidebar:];
-[FILocationPopUp ubiquityIdentityChanged];
-[FILocationPopUp adjustLocationPopUpConfiguration];
-[FILocationPopUp menuNeedsUpdate:];
-[FILocationPopUp buildMenuAsync];
-[FILocationPopUp performKeyEquivalent:];
-[FILocationPopUp shouldShowDevices];
-[FILocationPopUp setShouldShowDevices:];
-[FILocationPopUp shouldShowFavorites];
-[FILocationPopUp setShouldShowFavorites:];
-[FILocationPopUp shouldIncludeAncestors];
-[FILocationPopUp setShouldIncludeAncestors:];
-[FILocationPopUp shouldShowKeyEquivalents];
-[FILocationPopUp setShouldShowKeyEquivalents:];
-[FILocationPopUp shouldAllowTargetingCloud];
-[FILocationPopUp setShouldAllowTargetingCloud:];

@end

@interface FILocationPopUpSectionView : FI_TUpdateLayerView

/* class methods */
+[FILocationPopUpSectionView sectionViewWithTitle:];
+[FILocationPopUpSectionView menuTitleAttributes];

@end

@interface FIMouseDownCanMoveWindowClipView : NSClipView

/* instance methods */
-[FIMouseDownCanMoveWindowClipView mouseDownCanMoveWindow];

@end

@interface FIRadialProgressLayer : FI_TAirDropProgressLayer

/* instance methods */
-[FIRadialProgressLayer drawInContext:];

@end

@interface FIRadialProgressView : FI_TUpdateLayerView <CALayerDelegate> {
    /* instance variables */
    {TNSRef<FIRadialProgressLayer, void>="fRef"@"FIRadialProgressLayer"} _progressLayer;
}

@property (Td,N) percentComplete;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FIRadialProgressView initCommon];
-[FIRadialProgressView percentComplete];
-[FIRadialProgressView setPercentComplete:];
-[FIRadialProgressView resetProgress];
-[FIRadialProgressView layer:shouldInheritContentsScale:fromWindow:];

@end

@interface FITagEditorView : NSControl {
    /* instance variables */
    @"NSObject<FITagEditorDelegate>" _delegate;
    @ _controller;
    @ _reserved;
    @ _reserved2;
    @ _reserved3;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _tagEditorDidFinishEditingObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _suggestionsWillShowObserver;
}

@property (T@"FI_TTagEditorController",&,N,V_controller) controller;
@property (T@"NSObject<FITagEditorDelegate>",W,V_delegate) delegate;
@property (T@"NSArray",C,D) tags;

/* class methods */
+[FITagEditorView accessibilityIsSingleCelled];

/* instance methods */
-[FITagEditorView initWithFrame:];
-[FITagEditorView viewDidChangeEffectiveAppearance];
-[FITagEditorView dealloc];
-[FITagEditorView controller];
-[FITagEditorView taggingTokenField];
-[FITagEditorView suggestionsWindowWillShow];
-[FITagEditorView didFinishEditing];
-[FITagEditorView setTags:];
-[FITagEditorView tags];
-[FITagEditorView setOptions:];
-[FITagEditorView target];
-[FITagEditorView setTarget:];
-[FITagEditorView action];
-[FITagEditorView setAction:];
-[FITagEditorView tag];
-[FITagEditorView setTag:];
-[FITagEditorView isEnabled];
-[FITagEditorView setEnabled:];
-[FITagEditorView sizeToFit];
-[FITagEditorView userInterfaceLayoutDirection];
-[FITagEditorView setUserInterfaceLayoutDirection:];
-[FITagEditorView isEditable];
-[FITagEditorView setEditable:];
-[FITagEditorView isSelectable];
-[FITagEditorView setSelectable:];
-[FITagEditorView selectText:];
-[FITagEditorView accessibilityIsIgnored];
-[FITagEditorView delegate];
-[FITagEditorView setDelegate:];
-[FITagEditorView setController:];

@end

@interface FITopBarContainerView : FI_TView

/* instance methods */
-[FITopBarContainerView mouseDown:];
-[FITopBarContainerView acceptsFirstMouse:];

@end

@interface FITopBarTitlebarAccessoryViewController : NSTitlebarAccessoryViewController

/* instance methods */
-[FITopBarTitlebarAccessoryViewController loadView];

@end

@interface FIVisualEffectView : NSVisualEffectView

/* instance methods */
-[FIVisualEffectView acceptsFirstMouse:];

@end

@interface FI_FinderResolvedURL : NSObject {
    /* instance variables */
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _node;
    {TNSRef<NSURL, void>="fRef"@"NSURL"} _url;
}

/* instance methods */
-[FI_FinderResolvedURL initWithURL:andNode:];
-[FI_FinderResolvedURL node];
-[FI_FinderResolvedURL url];

@end

@interface FI_FinderURLResolver : NSObject {
    /* instance variables */
    {TSpinLock="fSpinLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}} _lock;
    {TNSRef<NSMutableDictionary, void>="fRef"@"NSMutableDictionary"} _resolvedURLMap;
    {TNSWeakPtr<FI_TRunAfterHelper, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _resolutionCompletedToken;
    B _tornDown;
}

/* class methods */
+[FI_FinderURLResolver resolver];
+[FI_FinderURLResolver tearDown];

/* instance methods */
-[FI_FinderURLResolver tearDown];
-[FI_FinderURLResolver init];
-[FI_FinderURLResolver cancelResolutions];
-[FI_FinderURLResolver resolutionCompleted:];
-[FI_FinderURLResolver resolveURLAsync:];
-[FI_FinderURLResolver nodeForURL:];

@end

@interface FI_FolderNameFieldFormatter : NSFormatter {
    /* instance variables */
    @"NSSavePanel" _panel;
}

/* instance methods */
-[FI_FolderNameFieldFormatter initWithPanel:];
-[FI_FolderNameFieldFormatter stringForObjectValue:];
-[FI_FolderNameFieldFormatter getObjectValue:forString:errorDescription:];
-[FI_FolderNameFieldFormatter isPartialStringValid:proposedSelectedRange:originalString:originalSelectedRange:errorDescription:];

@end

@interface FI_IActionButtonCell : FI_TButtonCell {
    /* instance variables */
    B _inRollOverState;
}

@property (TB,R,V_inRollOverState) inRollOverState;

/* instance methods */
-[FI_IActionButtonCell init];
-[FI_IActionButtonCell initCommon];
-[FI_IActionButtonCell isOpaque];
-[FI_IActionButtonCell imageForActionButtonState:];
-[FI_IActionButtonCell isSelected];
-[FI_IActionButtonCell updateActionButtonImage];
-[FI_IActionButtonCell setBackgroundStyle:];
-[FI_IActionButtonCell setHighlighted:];
-[FI_IActionButtonCell drawInteriorWithFrame:inView:];
-[FI_IActionButtonCell mouseEntered:];
-[FI_IActionButtonCell mouseExited:];
-[FI_IActionButtonCell inRollOverState];

@end

@interface FI_IAsyncNodeOperation : NSObject {
    /* instance variables */
    ^{OpaqueOperationRef=} _operationRef;
    {TOperationMonitor="fMonitorData"^{OpaqueMonitorData}"fCancelRequested"C"fStatus"^{OperationStatus}"fAccumulatedStatusMask"I"fStatusChangeInterval"I"fRequestSemaphoreID"^{DSSemaphore}"fQueue"^{OpaqueEventQueue}"fTickleProc"^?"fUniqueNameProc"^?"fVersion"i"fEventHandler"@?} _operationMonitor;
    {vector<TOperationRecord, std::__1::allocator<TOperationRecord> >="__begin_"^{TOperationRecord}"__end_"^{TOperationRecord}"__end_cap_"{__compressed_pair<TOperationRecord *, std::__1::allocator<TOperationRecord> >="__value_"^{TOperationRecord}}} _operationRecordList;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _nodes;
    {shared_ptr<TAsyncNodeOperationAssistant>="__ptr_"^{TAsyncNodeOperationAssistant}"__cntrl_"^{__shared_weak_count}} _operationAssistant;
    {OperationIterator="fData"^{OpaqueOperationData}"fFirstProc"^?"fNextProc"^?} _operationIterator;
    {__wrap_iter<TOperationRecord *>="__i"^{TOperationRecord}} _operationRecordIter;
    {OperationStatus="fStage"I"fCurrentName"{HFSUniStr255="length"S"unicode"[255S]}"fTimeEstimate"q"fItemsTotal"q"fItemsCompleted"q"fBytesTotal"q"fBytesCompleted"q"fFSItemsTotal"q"fFSItemsCompleted"q} _status;
    {TNSWeakPtr<NSObject<IAsyncNodeOperationDelegateProtocol>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
    I _respondsToFlags;
    I _options;
    @"FI_IAsyncNodeOperation" _selfReference;
}

@property (T@"FI_IAsyncNodeOperation",&,N,V_selfReference) selfReference;
@property (T@"NSObject<IAsyncNodeOperationDelegateProtocol>",W,D,N) delegate;
@property (TI,V_options) options;

/* class methods */
+[FI_IAsyncNodeOperation operationWithNodes:];

/* instance methods */
-[FI_IAsyncNodeOperation initWithNodes:];
-[FI_IAsyncNodeOperation dealloc];
-[FI_IAsyncNodeOperation delegate];
-[FI_IAsyncNodeOperation setDelegate:];
-[FI_IAsyncNodeOperation nodes];
-[FI_IAsyncNodeOperation firstNodeName];
-[FI_IAsyncNodeOperation authorizationPrompt];
-[FI_IAsyncNodeOperation startOperation];
-[FI_IAsyncNodeOperation cancelCurrentSuboperation];
-[FI_IAsyncNodeOperation cancelOperation];
-[FI_IAsyncNodeOperation configureForNodes:];
-[FI_IAsyncNodeOperation configureOperationRecord:forIndex:];
-[FI_IAsyncNodeOperation configureOperationRecord:forNode:];
-[FI_IAsyncNodeOperation operationIterFirst];
-[FI_IAsyncNodeOperation operationIterNext];
-[FI_IAsyncNodeOperation resetOperationRecordIter];
-[FI_IAsyncNodeOperation handleStatusNotification:];
-[FI_IAsyncNodeOperation handleErrorNotification:error:];
-[FI_IAsyncNodeOperation handleSuboperationStarted:];
-[FI_IAsyncNodeOperation handleSuboperationCompleted:targetNode:];
-[FI_IAsyncNodeOperation handleCompletedNotification];
-[FI_IAsyncNodeOperation options];
-[FI_IAsyncNodeOperation setOptions:];
-[FI_IAsyncNodeOperation selfReference];
-[FI_IAsyncNodeOperation setSelfReference:];

@end

@interface FI_IBaseTableViewController : FI_TViewController {
    /* instance variables */
    @"NSObjectController" _dataSource;
    {TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"} _columnIndexesToResizeToFitContents;
    {TNSWeakPtr<FI_TRunAfterHelper, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _updateColumnWidthsToFitContentsToken;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _arrangedObjectsObserver;
}

@property (T@"NSIndexSet",&,D,N) columnIndexesToResizeToFitContents;

/* instance methods */
-[FI_IBaseTableViewController viewLoaded];
-[FI_IBaseTableViewController dealloc];
-[FI_IBaseTableViewController dataSourceClass];
-[FI_IBaseTableViewController _dataSource];
-[FI_IBaseTableViewController setView:];
-[FI_IBaseTableViewController columnIndexesToResizeToFitContents];
-[FI_IBaseTableViewController setColumnIndexesToResizeToFitContents:];
-[FI_IBaseTableViewController addColumn:];
-[FI_IBaseTableViewController selectionIndexesForProposedSelection:];
-[FI_IBaseTableViewController updateColumnWidthsToFitContents];
-[FI_IBaseTableViewController arrangedObjectsChanged];

@end

@interface FI_IPropertyArrayApplicator : FI_IPropertyValueApplicator

@end

@interface FI_IPropertyArrayExtractor : FI_IPropertyValueExtractor

@end

@interface FI_IPropertyCreationDateExtractor : FI_IPropertyDateExtractor

/* instance methods */
-[FI_IPropertyCreationDateExtractor defaultValue];
-[FI_IPropertyCreationDateExtractor extractValueFromNodes:];
-[FI_IPropertyCreationDateExtractor needsUpdateForProperty:];

@end

@interface FI_IPropertyDateExtractor : FI_IPropertyValueExtractor

@end

@interface FI_IPropertyDictionaryExtractor : FI_IPropertyValueExtractor

@end

@interface FI_IPropertyFINodeExtractor : FI_IPropertyValueExtractor

@end

@interface FI_IPropertyImageExtractor : FI_IPropertyValueExtractor

@end

@interface FI_IPropertyLastOpenedDateExtractor : FI_IPropertyDateExtractor

/* instance methods */
-[FI_IPropertyLastOpenedDateExtractor init];
-[FI_IPropertyLastOpenedDateExtractor defaultValue];
-[FI_IPropertyLastOpenedDateExtractor prefetchValueOnSecondaryThread:cancelled:];
-[FI_IPropertyLastOpenedDateExtractor extractValueFromNodes:];
-[FI_IPropertyLastOpenedDateExtractor needsUpdateForProperty:];
-[FI_IPropertyLastOpenedDateExtractor flush];

@end

@interface FI_IPropertyModificationDateExtractor : FI_IPropertyDateExtractor

/* instance methods */
-[FI_IPropertyModificationDateExtractor isApplicableToNodes:];
-[FI_IPropertyModificationDateExtractor defaultValue];
-[FI_IPropertyModificationDateExtractor extractValueFromNodes:];
-[FI_IPropertyModificationDateExtractor needsUpdateForProperty:];

@end

@interface FI_IPropertyScrollViewController : FI_IPropertyValueApplicatorController {
    /* instance variables */
    @"NSView" _subview;
}

@property (T@"NSView",&,N,V_subview) subview;

/* instance methods */
-[FI_IPropertyScrollViewController aboutToTearDown];
-[FI_IPropertyScrollViewController subview];
-[FI_IPropertyScrollViewController setSubview:];

@end

@interface FI_IPropertySizeExtractor : FI_IPropertyValueExtractor {
    /* instance variables */
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _nodesToSize;
    {map<TFENode, TNSRef<NSMutableDictionary, void>, std::__1::less<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TNSRef<NSMutableDictionary, void> > > >="__tree_"{__tree<std::__1::__value_type<TFENode, TNSRef<NSMutableDictionary, void> >, std::__1::__map_value_compare<TFENode, std::__1::__value_type<TFENode, TNSRef<NSMutableDictionary, void> >, std::__1::less<TFENode>, true>, std::__1::allocator<std::__1::__value_type<TFENode, TNSRef<NSMutableDictionary, void> > > >="__begin_node_"^{__tree_end_node<std::__1::__tree_node_base<void *> *>}"__pair1_"{__compressed_pair<std::__1::__tree_end_node<std::__1::__tree_node_base<void *> *>, std::__1::allocator<std::__1::__tree_node<std::__1::__value_type<TFENode, TNSRef<NSMutableDictionary, void> >, void *> > >="__value_"{__tree_end_node<std::__1::__tree_node_base<void *> *>="__left_"^{__tree_node_base<void *>}}}"__pair3_"{__compressed_pair<unsigned long, std::__1::__map_value_compare<TFENode, std::__1::__value_type<TFENode, TNSRef<NSMutableDictionary, void> >, std::__1::less<TFENode>, true> >="__value_"Q}}} _nodesAndSizeMap;
}

/* instance methods */
-[FI_IPropertySizeExtractor init];
-[FI_IPropertySizeExtractor needsUpdateForProperty:];
-[FI_IPropertySizeExtractor isApplicableToNodes:];
-[FI_IPropertySizeExtractor prefetchValueOnSecondaryThread:cancelled:];
-[FI_IPropertySizeExtractor extractValueFromNodes:];
-[FI_IPropertySizeExtractor extractValueFromNode:];
-[FI_IPropertySizeExtractor computeValue];
-[FI_IPropertySizeExtractor setValue:forProperty:ofNode:];
-[FI_IPropertySizeExtractor valueForProperty:ofNode:];
-[FI_IPropertySizeExtractor sumValueForProperty:];
-[FI_IPropertySizeExtractor isWaitingForPendingNodes];
-[FI_IPropertySizeExtractor isWaitingForPendingNode:];
-[FI_IPropertySizeExtractor value];
-[FI_IPropertySizeExtractor updateNeededWithChangedMap:];
-[FI_IPropertySizeExtractor updateNeededWithUpdateList:];
-[FI_IPropertySizeExtractor flush];

@end

@interface FI_IPropertyTextExtractor : FI_IPropertyValueExtractor

/* instance methods */
-[FI_IPropertyTextExtractor defaultValue];

@end

@interface FI_IPropertyValueApplicator : NSObject

/* class methods */
+[FI_IPropertyValueApplicator applicator];

/* instance methods */
-[FI_IPropertyValueApplicator applyValue:toNodes:];
-[FI_IPropertyValueApplicator canModifyNodes:];

@end

@interface FI_IPropertyValueApplicatorController : FI_IPropertyValueController {
    /* instance variables */
    {TNSRef<FI_IPropertyValueApplicator, void>="fRef"@"FI_IPropertyValueApplicator"} _valueApplicator;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _nodes;
}

@property (T@"FI_IPropertyValueApplicator",&,D) valueApplicator;

/* instance methods */
-[FI_IPropertyValueApplicatorController valueApplicator];
-[FI_IPropertyValueApplicatorController setValueApplicator:];
-[FI_IPropertyValueApplicatorController updateWithNodes:];
-[FI_IPropertyValueApplicatorController setValueToNodesApplicator:];
-[FI_IPropertyValueApplicatorController setCanModifyNodesGetter:];
-[FI_IPropertyValueApplicatorController applyValueToNodes:];
-[FI_IPropertyValueApplicatorController nodesWillChange];
-[FI_IPropertyValueApplicatorController nodes];
-[FI_IPropertyValueApplicatorController nodesDidChange];
-[FI_IPropertyValueApplicatorController canModifyNodes:];

@end

@interface FI_IPropertyValueController : FI_TViewController <TMarkTornDown> {
    /* instance variables */
    {TNSRef<NSObject, void>="fRef"@"NSObject"} _value;
    {TNSRef<FI_IPropertyValueExtractor, void>="fRef"@"FI_IPropertyValueExtractor"} _valueExtractor;
    B _shouldBeVisible;
    B _shouldBeEnabled;
    B _isTornDown;
}

@property (T@"NSObject",&,D,N) value;
@property (T@"FI_IPropertyValueExtractor",&,D,N) valueExtractor;
@property (TB,N,V_shouldBeVisible) shouldBeVisible;
@property (TB,N,V_shouldBeEnabled) shouldBeEnabled;
@property (TB,GisTornDown,V_isTornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_IPropertyValueController propertyValueController];

/* instance methods */
-[FI_IPropertyValueController initCommon];
-[FI_IPropertyValueController aboutToTearDown];
-[FI_IPropertyValueController defaultValue];
-[FI_IPropertyValueController value];
-[FI_IPropertyValueController setValue:];
-[FI_IPropertyValueController setValueFromNodesExtractor:];
-[FI_IPropertyValueController setIsApplicableToNodesGetter:];
-[FI_IPropertyValueController setNeedsUpdateForPropertyGetter:];
-[FI_IPropertyValueController valueExtractor];
-[FI_IPropertyValueController setValueExtractor:];
-[FI_IPropertyValueController updateWithNodes:];
-[FI_IPropertyValueController extractValueFromNodes:];
-[FI_IPropertyValueController needsUpdateForProperty:];
-[FI_IPropertyValueController isApplicableToNodes:];
-[FI_IPropertyValueController flush];
-[FI_IPropertyValueController canModifyNodes:];
-[FI_IPropertyValueController handleBulkNodesChanged:observedNodes:];
-[FI_IPropertyValueController handleBulkNodesDeleted:observedNodes:];
-[FI_IPropertyValueController handleNodesGoingAway:];
-[FI_IPropertyValueController handleNodeMDAttributesChanged:attributes:isDisplayAttributes:];
-[FI_IPropertyValueController shouldBeVisible];
-[FI_IPropertyValueController setShouldBeVisible:];
-[FI_IPropertyValueController shouldBeEnabled];
-[FI_IPropertyValueController setShouldBeEnabled:];
-[FI_IPropertyValueController isTornDown];
-[FI_IPropertyValueController setTornDown:];

@end

@interface FI_IPropertyValueExtractor : NSObject {
    /* instance variables */
    B _shouldPrefetchValue;
    B _forPreview;
}

@property (TB,V_shouldPrefetchValue) shouldPrefetchValue;
@property (TB,V_forPreview) forPreview;

/* class methods */
+[FI_IPropertyValueExtractor extractor];

/* instance methods */
-[FI_IPropertyValueExtractor prefetchValueOnSecondaryThread:cancelled:];
-[FI_IPropertyValueExtractor extractValueFromNodes:];
-[FI_IPropertyValueExtractor defaultValue];
-[FI_IPropertyValueExtractor needsUpdateForProperty:];
-[FI_IPropertyValueExtractor isApplicableToNodes:];
-[FI_IPropertyValueExtractor flush];
-[FI_IPropertyValueExtractor shouldPrefetchValue];
-[FI_IPropertyValueExtractor setShouldPrefetchValue:];
-[FI_IPropertyValueExtractor forPreview];
-[FI_IPropertyValueExtractor setForPreview:];

@end

@interface FI_ISpotlightAttributesExtractor : FI_IPropertyDictionaryExtractor {
    /* instance variables */
    {TNSRef<NSArray<NSString *>, void>="fRef"@"NSArray"} _attributeNames;
}

/* instance methods */
-[FI_ISpotlightAttributesExtractor init];
-[FI_ISpotlightAttributesExtractor defaultValue];
-[FI_ISpotlightAttributesExtractor attributeNamesForNode:];
-[FI_ISpotlightAttributesExtractor prefetchValueOnSecondaryThread:cancelled:];
-[FI_ISpotlightAttributesExtractor attributeNamesForNodes:];
-[FI_ISpotlightAttributesExtractor isApplicableToNodes:];
-[FI_ISpotlightAttributesExtractor extractValueFromNodes:];
-[FI_ISpotlightAttributesExtractor needsUpdateForProperty:];
-[FI_ISpotlightAttributesExtractor flush];
-[FI_ISpotlightAttributesExtractor whichAttributeValues];
-[FI_ISpotlightAttributesExtractor mergeAttributes:withNewAttributes:forNode:];

@end

@interface FI_NSArray_IsEmptyOrNilValueTransformer : NSValueTransformer

/* class methods */
+[FI_NSArray_IsEmptyOrNilValueTransformer transformedValueClass];
+[FI_NSArray_IsEmptyOrNilValueTransformer allowsReverseTransformation];

/* instance methods */
-[FI_NSArray_IsEmptyOrNilValueTransformer transformedValue:];

@end

@interface FI_NSArray_IsNotEmptyOrNilValueTransformer : FI_NSArray_IsEmptyOrNilValueTransformer

/* instance methods */
-[FI_NSArray_IsNotEmptyOrNilValueTransformer transformedValue:];

@end

@interface FI_NSDateToNSString_RelativeFullDateTime_Transformer : NSValueTransformer

/* class methods */
+[FI_NSDateToNSString_RelativeFullDateTime_Transformer transformedValueClass];
+[FI_NSDateToNSString_RelativeFullDateTime_Transformer allowsReverseTransformation];

/* instance methods */
-[FI_NSDateToNSString_RelativeFullDateTime_Transformer transformedValue:];

@end

@interface FI_NSDateToNSString_RelativeMediumDateTime_Transformer : NSValueTransformer

/* class methods */
+[FI_NSDateToNSString_RelativeMediumDateTime_Transformer transformedValueClass];
+[FI_NSDateToNSString_RelativeMediumDateTime_Transformer allowsReverseTransformation];

/* instance methods */
-[FI_NSDateToNSString_RelativeMediumDateTime_Transformer transformedValue:];

@end

@interface FI_NSString_IsEmptyOrNilValueTransformer : NSValueTransformer

/* class methods */
+[FI_NSString_IsEmptyOrNilValueTransformer transformedValueClass];
+[FI_NSString_IsEmptyOrNilValueTransformer allowsReverseTransformation];

/* instance methods */
-[FI_NSString_IsEmptyOrNilValueTransformer transformedValue:];

@end

@interface FI_NSString_IsNotEmptyOrNilValueTransformer : FI_NSString_IsEmptyOrNilValueTransformer

/* instance methods */
-[FI_NSString_IsNotEmptyOrNilValueTransformer transformedValue:];

@end

@interface FI_NewFolderController : NSWindowController {
    /* instance variables */
    @"NSSavePanel" _savePanel;
    @"FI_TTextField" _promptField;
    @"NSTextField" _folderNameField;
    @"NSTextField" _errorMessage;
    @"NSButton" _cancelButton;
    @"NSButton" _okButton;
}

/* instance methods */
-[FI_NewFolderController init];
-[FI_NewFolderController _folderPath];
-[FI_NewFolderController parentName];
-[FI_NewFolderController _updateOkButtonEnabledStateAndErrorMessage];
-[FI_NewFolderController controlTextDidChange:];
-[FI_NewFolderController _defaultNewFolderName];
-[FI_NewFolderController isRunning];
-[FI_NewFolderController runModalForSavePanel:];
-[FI_NewFolderController legalNameCheck:];
-[FI_NewFolderController ok:];
-[FI_NewFolderController cancel:];

@end

@interface FI_SegmentedCell : NSSegmentedCell

@end

@interface FI_TAddressTextFieldCell : NSTextFieldCell

/* instance methods */
-[FI_TAddressTextFieldCell _textAttributes];

@end

@interface FI_TAirDropCompToCompNetNotAllowedDelegate : NSObject <FI_TAirDropNotAvailableDelegateProtocol>

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TAirDropCompToCompNetNotAllowedDelegate explanationText];
-[FI_TAirDropCompToCompNetNotAllowedDelegate buttonTitle];
-[FI_TAirDropCompToCompNetNotAllowedDelegate actionButtonPressed:];

@end

@interface FI_TAirDropDiscoveryController : NSObject <SFAirDropDiscoveryControllerDelegate> {
    /* instance variables */
    {TNSRef<SFAirDropDiscoveryController, void>="fRef"@"SFAirDropDiscoveryController"} _discoveryController;
    B _isLegacyMachine;
    q _discoverableMode;
    B _isLegacyModeEnabled;
    B _isLegacyModeSettable;
    B _isLegacyModeSupported;
}

@property (TB,R,N,GisLegacyMachine,V_isLegacyMachine) legacyMachine;
@property (Tq,N,V_discoverableMode) discoverableMode;
@property (TB,N,GisLegacyModeEnabled,V_isLegacyModeEnabled) legacyModeEnabled;
@property (TB,R,N,GisLegacyModeSettable,V_isLegacyModeSettable) legacyModeSettable;
@property (TB,R,N,GisLegacyModeSupported,V_isLegacyModeSupported) legacyModeSupported;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TAirDropDiscoveryController controller];

/* instance methods */
-[FI_TAirDropDiscoveryController _init];
-[FI_TAirDropDiscoveryController init];
-[FI_TAirDropDiscoveryController dealloc];
-[FI_TAirDropDiscoveryController setDiscoverableMode:];
-[FI_TAirDropDiscoveryController _setDiscoverableModeForUpdateState:];
-[FI_TAirDropDiscoveryController setLegacyModeEnabled:];
-[FI_TAirDropDiscoveryController _setLegacyModeEnabledForUpdateState:];
-[FI_TAirDropDiscoveryController _setLegacyMachineForUpdateState:];
-[FI_TAirDropDiscoveryController _setLegacyModeSettableForUpdateState:];
-[FI_TAirDropDiscoveryController updateState];
-[FI_TAirDropDiscoveryController discoveryControllerSettingsDidChange:];
-[FI_TAirDropDiscoveryController discoveryControllerVisibilityDidChange:];
-[FI_TAirDropDiscoveryController discoveryControllerLegacyModePropertiesDidChange:];
-[FI_TAirDropDiscoveryController isLegacyMachine];
-[FI_TAirDropDiscoveryController discoverableMode];
-[FI_TAirDropDiscoveryController isLegacyModeEnabled];
-[FI_TAirDropDiscoveryController isLegacyModeSettable];
-[FI_TAirDropDiscoveryController isLegacyModeSupported];

@end

@interface FI_TAirDropLegacyModeButtonController : FI_TViewController {
    /* instance variables */
    {TNSRef<FI_TAirDropDiscoveryController, void>="fRef"@"FI_TAirDropDiscoveryController"} _discoveryController;
    {TNSRef<FI_TAirDropLegacyModePopoverViewController, void>="fRef"@"FI_TAirDropLegacyModePopoverViewController"} _popoverViewContoller;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _popoverWillCloseObserver;
}

@property (T@"FI_TAirDropDiscoveryController",R) discoveryController;
@property (TB,R,GisLegacyModeSupported) legacyModeSupported;
@property (T@"NSString",R,&,D,N) buttonTitle;

/* class methods */
+[FI_TAirDropLegacyModeButtonController keyPathsForValuesAffectingButtonTitle];
+[FI_TAirDropLegacyModeButtonController keyPathsForValuesAffectingLegacyModeSupported];

/* instance methods */
-[FI_TAirDropLegacyModeButtonController initCommon];
-[FI_TAirDropLegacyModeButtonController discoveryController];
-[FI_TAirDropLegacyModeButtonController buttonTitle];
-[FI_TAirDropLegacyModeButtonController buttonPressed:];
-[FI_TAirDropLegacyModeButtonController isLegacyModeSupported];
-[FI_TAirDropLegacyModeButtonController popoverWillClose];

@end

@interface FI_TAirDropLegacyModePopoverViewController : FI_TViewController {
    /* instance variables */
    {TNSRef<FI_TAirDropDiscoveryController, void>="fRef"@"FI_TAirDropDiscoveryController"} _discoveryController;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _legacyModeEnabledObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _legacyMachineObserver;
    {TNSRef<FI_TPopoverController, void>="fRef"@"FI_TPopoverController"} _popoverController;
    @"FI_TTextField" _messageTextField;
    @"FI_TButton" _toggleLegacyModeButton;
}

@property (T@"FI_TAirDropDiscoveryController",R) discoveryController;
@property (T@"NSString",R,&,D,N) messageText;
@property (T@"NSString",R,&,D,N) buttonTitle;
@property (TB,R,D,N) isButtonEnabled;

/* class methods */
+[FI_TAirDropLegacyModePopoverViewController keyPathsForValuesAffectingIsLegacyMachine];
+[FI_TAirDropLegacyModePopoverViewController keyPathsForValuesAffectingIsButtonEnabled];

/* instance methods */
-[FI_TAirDropLegacyModePopoverViewController initCommon];
-[FI_TAirDropLegacyModePopoverViewController viewLoaded];
-[FI_TAirDropLegacyModePopoverViewController nibName];
-[FI_TAirDropLegacyModePopoverViewController discoveryController];
-[FI_TAirDropLegacyModePopoverViewController setPopoverController:];
-[FI_TAirDropLegacyModePopoverViewController isLegacyMachine];
-[FI_TAirDropLegacyModePopoverViewController isButtonEnabled];
-[FI_TAirDropLegacyModePopoverViewController messageText];
-[FI_TAirDropLegacyModePopoverViewController buttonTitle];
-[FI_TAirDropLegacyModePopoverViewController toggleAirDropLegacyMode:];
-[FI_TAirDropLegacyModePopoverViewController legacyModeOrMachineChanged];

@end

@interface FI_TAirDropNoBluetoothDelegate : NSObject <FI_TAirDropNotAvailableDelegateProtocol>

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TAirDropNoBluetoothDelegate explanationText];
-[FI_TAirDropNoBluetoothDelegate buttonTitle];
-[FI_TAirDropNoBluetoothDelegate actionButtonPressed:];

@end

@interface FI_TAirDropNoWiFiDelegate : NSObject <FI_TAirDropNotAvailableDelegateProtocol>

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TAirDropNoWiFiDelegate explanationText];
-[FI_TAirDropNoWiFiDelegate buttonTitle];
-[FI_TAirDropNoWiFiDelegate actionButtonPressed:];

@end

@interface FI_TAirDropNoWifiOrBluetoothDelegate : NSObject <FI_TAirDropNotAvailableDelegateProtocol>

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TAirDropNoWifiOrBluetoothDelegate explanationText];
-[FI_TAirDropNoWifiOrBluetoothDelegate buttonTitle];
-[FI_TAirDropNoWifiOrBluetoothDelegate actionButtonPressed:];

@end

@interface FI_TAirDropProgressLayer : FI_TLayer {
    /* instance variables */
    d _endAngle;
    B _indeterminate;
}

@property (Td,V_endAngle) endAngle;
@property (Td,D,N) percentComplete;
@property (TB,N,V_indeterminate) indeterminate;

/* class methods */
+[FI_TAirDropProgressLayer needsDisplayForKey:];

/* instance methods */
-[FI_TAirDropProgressLayer init];
-[FI_TAirDropProgressLayer initWithLayer:];
-[FI_TAirDropProgressLayer setEndAngleAnimated:];
-[FI_TAirDropProgressLayer percentComplete];
-[FI_TAirDropProgressLayer setPercentComplete:];
-[FI_TAirDropProgressLayer setIndeterminate:];
-[FI_TAirDropProgressLayer drawInContext:];
-[FI_TAirDropProgressLayer drawProgressRing:];
-[FI_TAirDropProgressLayer endAngle];
-[FI_TAirDropProgressLayer setEndAngle:];
-[FI_TAirDropProgressLayer indeterminate];

@end

@interface FI_TAirDropProgressView : FI_TUpdateLayerView <CALayerDelegate> {
    /* instance variables */
    {TNSRef<FI_TAirDropProgressLayer, void>="fRef"@"FI_TAirDropProgressLayer"} _progressLayer;
    B _pressed;
}

@property (Td,D,N) percentComplete;
@property (TB,D,N) indeterminate;
@property (TB,N,V_pressed) pressed;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TAirDropProgressView initCommon];
-[FI_TAirDropProgressView awakeFromNib];
-[FI_TAirDropProgressView setPressed:];
-[FI_TAirDropProgressView updateLayer];
-[FI_TAirDropProgressView percentComplete];
-[FI_TAirDropProgressView setPercentComplete:];
-[FI_TAirDropProgressView indeterminate];
-[FI_TAirDropProgressView setIndeterminate:];
-[FI_TAirDropProgressView resetProgress];
-[FI_TAirDropProgressView shouldShowProgressLayer];
-[FI_TAirDropProgressView layer:shouldInheritContentsScale:fromWindow:];
-[FI_TAirDropProgressView pressed];

@end

@interface FI_TAirDropWiFiAccessPointNotAllowedDelegate : NSObject <FI_TAirDropNotAvailableDelegateProtocol>

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TAirDropWiFiAccessPointNotAllowedDelegate explanationText];
-[FI_TAirDropWiFiAccessPointNotAllowedDelegate buttonTitle];
-[FI_TAirDropWiFiAccessPointNotAllowedDelegate actionButtonPressed:];

@end

@interface FI_TAirDropWirelessSettingsController : NSObject <SFWirelessSettingsControllerDelegate> {
    /* instance variables */
    {TNSRef<SFWirelessSettingsController, void>="fRef"@"SFWirelessSettingsController"} _settingsController;
    B _isBluetoothEnabled;
    B _isWifiEnabled;
    B _deviceSupportsWAPI;
}

@property (TB,N,GisBluetoothEnabled,V_isBluetoothEnabled) bluetoothEnabled;
@property (TB,N,GisWifiEnabled,V_isWifiEnabled) wifiEnabled;
@property (TB,R,V_deviceSupportsWAPI) deviceSupportsWAPI;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TAirDropWirelessSettingsController controller];

/* instance methods */
-[FI_TAirDropWirelessSettingsController _init];
-[FI_TAirDropWirelessSettingsController dealloc];
-[FI_TAirDropWirelessSettingsController setBluetoothEnabled:];
-[FI_TAirDropWirelessSettingsController _setBluetoothEnabledForUpdateState:];
-[FI_TAirDropWirelessSettingsController setWifiEnabled:];
-[FI_TAirDropWirelessSettingsController _setWifiEnabledForUpdateState:];
-[FI_TAirDropWirelessSettingsController _setDeviceSupportsWAPIForUpdateState:];
-[FI_TAirDropWirelessSettingsController updateState];
-[FI_TAirDropWirelessSettingsController wirelessSettingsDidChange:];
-[FI_TAirDropWirelessSettingsController isBluetoothEnabled];
-[FI_TAirDropWirelessSettingsController isWifiEnabled];
-[FI_TAirDropWirelessSettingsController deviceSupportsWAPI];

@end

@interface FI_TAlertCallbackStub : NSObject <TStdAlertSheetClientProtocol> {
    /* instance variables */
    {TNSRef<FI_TAlertCallbackStub, void>="fRef"@"FI_TAlertCallbackStub"} fSelf;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _ok;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _cancel;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _other;
}

@property (T{function<void ()>={type=[32C]}^{__base<void ()>}},N,V_ok) ok;
@property (T{function<void ()>={type=[32C]}^{__base<void ()>}},N,V_cancel) cancel;
@property (T{function<void ()>={type=[32C]}^{__base<void ()>}},N,V_other) other;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TAlertCallbackStub init];
-[FI_TAlertCallbackStub stdAlertSheetOKButtonPressed];
-[FI_TAlertCallbackStub stdAlertSheetCancelButtonPressed];
-[FI_TAlertCallbackStub stdAlertSheetOtherButtonPressed];
-[FI_TAlertCallbackStub ok];
-[FI_TAlertCallbackStub setOk:];
-[FI_TAlertCallbackStub cancel];
-[FI_TAlertCallbackStub setCancel:];
-[FI_TAlertCallbackStub other];
-[FI_TAlertCallbackStub setOther:];

@end

@interface FI_TAnimationLayer : NSView {
    /* instance variables */
    B _selected;
    i _actionKind;
    {CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}} _clipRect;
}

@property (TB,N,V_selected) selected;
@property (T{CGRect={CGPoint=dd}{CGSize=dd}},N,V_clipRect) clipRect;

/* instance methods */
-[FI_TAnimationLayer initWithFrame:action:];
-[FI_TAnimationLayer isOpaque];
-[FI_TAnimationLayer isFlipped];
-[FI_TAnimationLayer selected];
-[FI_TAnimationLayer setSelected:];
-[FI_TAnimationLayer clipRect];
-[FI_TAnimationLayer setClipRect:];

@end

@interface FI_TArrangeByMenuController : NSObject {
    /* instance variables */
    @"NSMenu" _arrangeByMenu;
    @"NSMenu" _sortByMenu;
    @"NSMenuItem" _selectedGroupMenuItem;
    @"NSMenuItem" _selectedSortMenuItem;
    i _selectedGroupByTag;
    i _selectedSortByTag;
    i _groupBy;
    i _sortBy;
    B _inOpenSave;
    {TNSWeakPtr<FI_TViewOptionsSettingsController, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakViewOptionsSettingsController;
    {TNSRef<FI_TNodeViewSettings, void>="fRef"@"FI_TNodeViewSettings"} _viewSettings;
    {vector<TKeyValueBinder, std::__1::allocator<TKeyValueBinder> >="__begin_"^{TKeyValueBinder}"__end_"^{TKeyValueBinder}"__end_cap_"{__compressed_pair<TKeyValueBinder *, std::__1::allocator<TKeyValueBinder> >="__value_"^{TKeyValueBinder}}} _keyValueBinders;
}

@property (T@"NSMenu",&,N,V_arrangeByMenu) arrangeByMenu;
@property (T@"NSMenu",&,N,V_sortByMenu) sortByMenu;
@property (T@"FI_TViewOptionsSettingsController",W,D,N) viewOptionsSettingsController;
@property (T@"FI_TNodeViewSettings",&,D,N) viewSettings;
@property (Ti,N) groupBy;
@property (Ti,N) sortBy;
@property (Ti,N,V_selectedGroupByTag) selectedGroupByTag;
@property (Ti,N,V_selectedSortByTag) selectedSortByTag;
@property (TB,N,V_inOpenSave) inOpenSave;

/* instance methods */
-[FI_TArrangeByMenuController initWithViewSettings:];
-[FI_TArrangeByMenuController aboutToTearDown];
-[FI_TArrangeByMenuController groupBy];
-[FI_TArrangeByMenuController setGroupBy:];
-[FI_TArrangeByMenuController sortBy];
-[FI_TArrangeByMenuController setSortBy:];
-[FI_TArrangeByMenuController viewSettings];
-[FI_TArrangeByMenuController setViewSettings:];
-[FI_TArrangeByMenuController viewOptionsSettingsController];
-[FI_TArrangeByMenuController setViewOptionsSettingsController:];
-[FI_TArrangeByMenuController validateMenuItem:];
-[FI_TArrangeByMenuController setGroupBy:menuItem:];
-[FI_TArrangeByMenuController cmdArrangeByName:];
-[FI_TArrangeByMenuController cmdArrangeByKind:];
-[FI_TArrangeByMenuController cmdArrangeByApplication:];
-[FI_TArrangeByMenuController cmdArrangeByFinderTags:];
-[FI_TArrangeByMenuController cmdArrangeByVolume:];
-[FI_TArrangeByMenuController cmdArrangeByApplicationCategory:];
-[FI_TArrangeByMenuController cmdArrangeByDateLastOpened:];
-[FI_TArrangeByMenuController cmdArrangeByDateAdded:];
-[FI_TArrangeByMenuController cmdArrangeByDateModified:];
-[FI_TArrangeByMenuController cmdArrangeByDateCreated:];
-[FI_TArrangeByMenuController cmdArrangeBySize:];
-[FI_TArrangeByMenuController cmdArrangeByLabel:];
-[FI_TArrangeByMenuController cmdArrangeByNone:];
-[FI_TArrangeByMenuController setSortBy:menuItem:];
-[FI_TArrangeByMenuController cmdSortByNone:];
-[FI_TArrangeByMenuController cmdSortBySnapToGrid:];
-[FI_TArrangeByMenuController cmdSortByName:];
-[FI_TArrangeByMenuController cmdSortByKind:];
-[FI_TArrangeByMenuController cmdSortByDateLastOpened:];
-[FI_TArrangeByMenuController cmdSortByDateAdded:];
-[FI_TArrangeByMenuController cmdSortByDateModified:];
-[FI_TArrangeByMenuController cmdSortByDateCreated:];
-[FI_TArrangeByMenuController cmdSortBySize:];
-[FI_TArrangeByMenuController cmdSortByLabel:];
-[FI_TArrangeByMenuController removeCommandKeyEquivalents];
-[FI_TArrangeByMenuController menuTagForGroupBy:];
-[FI_TArrangeByMenuController menuTagForSortBy:];
-[FI_TArrangeByMenuController arrangeByMenu];
-[FI_TArrangeByMenuController setArrangeByMenu:];
-[FI_TArrangeByMenuController sortByMenu];
-[FI_TArrangeByMenuController setSortByMenu:];
-[FI_TArrangeByMenuController selectedGroupByTag];
-[FI_TArrangeByMenuController setSelectedGroupByTag:];
-[FI_TArrangeByMenuController selectedSortByTag];
-[FI_TArrangeByMenuController setSelectedSortByTag:];
-[FI_TArrangeByMenuController inOpenSave];
-[FI_TArrangeByMenuController setInOpenSave:];

@end

@interface FI_TArrangeByMenuItem : NSMenuItem {
    /* instance variables */
    {TNSRef<NSString, void>="fRef"@"NSString"} _titleWhileHidden;
    {TNSRef<NSAttributedString, void>="fRef"@"NSAttributedString"} _attributedTitleWhileHidden;
}

/* instance methods */
-[FI_TArrangeByMenuItem setHidden:];

@end

@interface FI_TArrangeBySegmentedControl : NSSegmentedControl {
    /* instance variables */
    {TNSRef<FIArrangeByMenuController, void>="fRef"@"FIArrangeByMenuController"} _arrangeByMenuController;
}

@property (T@"FIArrangeByMenuController",&,D,N) arrangeByMenuController;

/* instance methods */
-[FI_TArrangeBySegmentedControl arrangeByMenuController];
-[FI_TArrangeBySegmentedControl setArrangeByMenuController:];
-[FI_TArrangeBySegmentedControl mouseDown:];

@end

@interface FI_TBVDSBulkConfigChangedState : NSObject {
    /* instance variables */
    B _sortByChanged;
    B _groupByChanged;
    B _checkChildrenForTagsChanged;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _sortByCompletionHandler;
}

@property (TB,V_sortByChanged) sortByChanged;
@property (TB,V_groupByChanged) groupByChanged;
@property (TB,V_checkChildrenForTagsChanged) checkChildrenForTagsChanged;
@property (T{function<void ()>={type=[32C]}^{__base<void ()>}},V_sortByCompletionHandler) sortByCompletionHandler;

/* instance methods */
-[FI_TBVDSBulkConfigChangedState sortByChanged];
-[FI_TBVDSBulkConfigChangedState setSortByChanged:];
-[FI_TBVDSBulkConfigChangedState groupByChanged];
-[FI_TBVDSBulkConfigChangedState setGroupByChanged:];
-[FI_TBVDSBulkConfigChangedState checkChildrenForTagsChanged];
-[FI_TBVDSBulkConfigChangedState setCheckChildrenForTagsChanged:];
-[FI_TBVDSBulkConfigChangedState sortByCompletionHandler];
-[FI_TBVDSBulkConfigChangedState setSortByCompletionHandler:];

@end

@interface FI_TBVDSBusyStateIncrementer : NSObject {
    /* instance variables */
    {TNSWeakPtr<FI_TBrowserViewDataSource, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDataSource;
}

/* instance methods */
-[FI_TBVDSBusyStateIncrementer initWithDataSource:];
-[FI_TBVDSBusyStateIncrementer aboutToTearDown];
-[FI_TBVDSBusyStateIncrementer dealloc];

@end

@interface FI_TBVDSChangedNotificationData : NSObject {
    /* instance variables */
    {vector<std::__1::unordered_map<TFENode, TBVDSChangedPayload, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TBVDSChangedPayload> > >, std::__1::allocator<std::__1::unordered_map<TFENode, TBVDSChangedPayload, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TBVDSChangedPayload> > > > >="__begin_"^{unordered_map<TFENode, TBVDSChangedPayload, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TBVDSChangedPayload> > >}"__end_"^{unordered_map<TFENode, TBVDSChangedPayload, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TBVDSChangedPayload> > >}"__end_cap_"{__compressed_pair<std::__1::unordered_map<TFENode, TBVDSChangedPayload, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TBVDSChangedPayload> > > *, std::__1::allocator<std::__1::unordered_map<TFENode, TBVDSChangedPayload, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TBVDSChangedPayload> > > > >="__value_"^{unordered_map<TFENode, TBVDSChangedPayload, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TBVDSChangedPayload> > >}}} _dataSourceChangedList;
}

/* instance methods */
-[FI_TBVDSChangedNotificationData dataSourceChangedList];
-[FI_TBVDSChangedNotificationData mutableDataSourceChangedList];
-[FI_TBVDSChangedNotificationData isEmpty];
-[FI_TBVDSChangedNotificationData size];
-[FI_TBVDSChangedNotificationData clear];

@end

@interface FI_TBackgroundImageView : FI_TImageView

/* instance methods */
-[FI_TBackgroundImageView initCommon];
-[FI_TBackgroundImageView hitTest:];

@end

@interface FI_TBannerFactory : NSObject

/* class methods */
+[FI_TBannerFactory bannerViewControllerForType:];
+[FI_TBannerFactory bannerTypeForBanner:];
+[FI_TBannerFactory bannerTypeForContainerNode:isBackupBrowser:];

@end

@interface FI_TBannerViewController : FI_TViewController <TCoalescingNodeObserverProtocol> {
    /* instance variables */
    i _type;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _text;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _buttonTitle;
    B _isButtonEnabled;
    {shared_ptr<TCoalescingNodeObserverCocoaBridge>="__ptr_"^{TCoalescingNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _nodeObserver;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _observedNode;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _finderPrefsChangedObserver;
    @"NSButton" _learnMoreButton;
}

@property (T@"NSString",C,D,N) text;
@property (T@"NSString",C,D,N) buttonTitle;
@property (TB,GisButtonEnabled,V_isButtonEnabled) buttonEnabled;
@property (Ti,N,V_type) type;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TBannerViewController initWithBannerType:];
-[FI_TBannerViewController dealloc];
-[FI_TBannerViewController viewLoaded];
-[FI_TBannerViewController representedNode];
-[FI_TBannerViewController setRepresentedObject:];
-[FI_TBannerViewController setText:];
-[FI_TBannerViewController text];
-[FI_TBannerViewController setButtonTitle:];
-[FI_TBannerViewController buttonTitle];
-[FI_TBannerViewController setType:];
-[FI_TBannerViewController buttonPressed:];
-[FI_TBannerViewController updateBannerState];
-[FI_TBannerViewController buttonEnabledStateForTrashFolder];
-[FI_TBannerViewController buttonTitleForTrashFolder];
-[FI_TBannerViewController emptyTrash];
-[FI_TBannerViewController upgradeToICloudDrive:];
-[FI_TBannerViewController startObservingTargetNode];
-[FI_TBannerViewController stopObservingTargetNode];
-[FI_TBannerViewController populationChangedInContainerNode:];
-[FI_TBannerViewController coalescingNodeObserver:nodesAdded:toObservedNode:];
-[FI_TBannerViewController coalescingNodeObserver:nodesDeleted:fromObservedNode:];
-[FI_TBannerViewController coalescingNodeObserver:openSyncCompleted:];
-[FI_TBannerViewController coalescingNodeObserver:nodesChanged:inObservedNode:];
-[FI_TBannerViewController isButtonEnabled];
-[FI_TBannerViewController setButtonEnabled:];
-[FI_TBannerViewController type];

@end

@interface FI_TBaseBrowserViewController : FI_TViewController <NSDraggingSource, NSSharingServiceDelegate, NSSharingServicePickerDelegate, TBrowserViewDelegate, TDropOperationDelegateProtocol, TNodeTaskDelegateProtocol, TQLPreviewWindowControllerProtocol, TTypeSelectDelegate, TMarkTornDown, NSTouchBarDelegate, TFloatingInputWindowDelegateProtocol> {
    /* instance variables */
    {TNSRef<FI_TNodeViewSettings, void>="fRef"@"FI_TNodeViewSettings"} _viewSettings;
    d _iconSize;
    d _textSize;
    B _showIconPreview;
    B _isEditingTags;
    B _isTornDown;
    B _darkBackground;
    {TNSWeakPtr<FI_TBrowserContainerController, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakContainerController;
    B _allowsDraggingFilesIn;
    {TRef<__CFMachPort *, TRetainReleasePolicy<CFMachPortRef> >="fRef"^{__CFMachPort}} _modifierFlagsEventMonitor;
    {TRef<__CFRunLoopSource *, TRetainReleasePolicy<CFRunLoopSourceRef> >="fRef"^{__CFRunLoopSource}} _modifierFlagsEventSource;
    {TNSRef<NSEvent, void>="fRef"@"NSEvent"} _mouseDownEventForDrag;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _nodeToDoubleClick;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _orderedSelection;
    {TNSRef<NSSharingServicePicker, void>="fRef"@"NSSharingServicePicker"} _toolbarSharingServicePicker;
    {TNSRef<NSView, void>="fRef"@"NSView"} _anchoringViewForSharingService;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _browserViewWillMoveToWindowObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _browserViewDidMoveToWindowObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _browserViewEffectiveAppearanceObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _browserViewBackingPropertiesObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _browserWindowDidBecomeMainObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _browserWindowDidResignMainObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _browserWindowDidBecomeKeyObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _browserWindowDidResignKeyObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _tagsPopoverDidCloseObserver;
}

@property (T@"NSEvent",&,D,N) mouseDownEventForDrag;
@property (T{TFENode=^{OpaqueNodeRef}},V_nodeToDoubleClick) nodeToDoubleClick;
@property (T@"FI_TBrowserContainerController",W,D,N) containerController;
@property (T@"FI_TNodeViewSettings",&,D) viewSettings;
@property (Td,N,V_iconSize) iconSize;
@property (Td,R,N) scaleFactor;
@property (TB,R,N,GisDarkBackground,V_darkBackground) darkBackground;
@property (Td,N,V_textSize) textSize;
@property (TB,N,V_showIconPreview) showIconPreview;
@property (TQ,R,D,N) selectedNodesCount;
@property (TB,R,N,V_isEditingTags) isEditingTags;
@property (T@"NSView",&,N) anchoringViewForSharingService;
@property (TB,GisTornDown,V_isTornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TBaseBrowserViewController typeSelectControllerWithDelegate:];
+[FI_TBaseBrowserViewController canDownloadNow:];
+[FI_TBaseBrowserViewController addTagsItemsToFileMenu:];

/* instance methods */
-[FI_TBaseBrowserViewController performSelector:withObject:];
-[FI_TBaseBrowserViewController viewLoaded];
-[FI_TBaseBrowserViewController aboutToTearDown];
-[FI_TBaseBrowserViewController browserView];
-[FI_TBaseBrowserViewController scrollView];
-[FI_TBaseBrowserViewController containerController];
-[FI_TBaseBrowserViewController setContainerController:];
-[FI_TBaseBrowserViewController target];
-[FI_TBaseBrowserViewController focusNode];
-[FI_TBaseBrowserViewController resolvedTargetPath];
-[FI_TBaseBrowserViewController focusedOnSearchResults];
-[FI_TBaseBrowserViewController targetIsSearch];
-[FI_TBaseBrowserViewController isDesktopBrowser];
-[FI_TBaseBrowserViewController isTimeMachineBrowser];
-[FI_TBaseBrowserViewController isBackupBrowser];
-[FI_TBaseBrowserViewController inBrowseMode];
-[FI_TBaseBrowserViewController isLTRLocalization];
-[FI_TBaseBrowserViewController searchString];
-[FI_TBaseBrowserViewController itemCount];
-[FI_TBaseBrowserViewController parentNodeToOpen:];
-[FI_TBaseBrowserViewController reloadIconsInView];
-[FI_TBaseBrowserViewController openSelection];
-[FI_TBaseBrowserViewController openSelectionWithModifiers:allowTabs:];
-[FI_TBaseBrowserViewController openSelectedNodes:modifiers:allowTabs:];
-[FI_TBaseBrowserViewController flushNodeEvents];
-[FI_TBaseBrowserViewController delayNodeEventHandling:];
-[FI_TBaseBrowserViewController cancelDelayedNodeEventHandling];
-[FI_TBaseBrowserViewController flushNodeEventsWithCompletion:];
-[FI_TBaseBrowserViewController setAccessibilityForNode:inView:];
-[FI_TBaseBrowserViewController viewSettings];
-[FI_TBaseBrowserViewController setViewSettings:];
-[FI_TBaseBrowserViewController setIconSize:];
-[FI_TBaseBrowserViewController scaleFactor];
-[FI_TBaseBrowserViewController browserViewBackingPropertiesChanged];
-[FI_TBaseBrowserViewController browserViewEffectiveAppearanceChanged];
-[FI_TBaseBrowserViewController checkDarkBackground];
-[FI_TBaseBrowserViewController setTextSize:];
-[FI_TBaseBrowserViewController mouseDownEventForDrag];
-[FI_TBaseBrowserViewController setMouseDownEventForDrag:];
-[FI_TBaseBrowserViewController browserViewWillMoveToWindow:];
-[FI_TBaseBrowserViewController browserViewDidMoveToWindow];
-[FI_TBaseBrowserViewController windowDidBecomeMain:];
-[FI_TBaseBrowserViewController windowDidResignMain:];
-[FI_TBaseBrowserViewController windowDidBecomeKey:];
-[FI_TBaseBrowserViewController windowDidResignKey:];
-[FI_TBaseBrowserViewController nodeAtPoint:includeTarget:];
-[FI_TBaseBrowserViewController addSpatialDataForLocationInView:toPropertyList:];
-[FI_TBaseBrowserViewController addOffsetSpatialDataFromNodes:toPropertyList:];
-[FI_TBaseBrowserViewController offsetSpatialData:];
-[FI_TBaseBrowserViewController useSpecialInFlightAnimation];
-[FI_TBaseBrowserViewController prepareSnapToGridForNode:];
-[FI_TBaseBrowserViewController startEditingNodeNowOrLater:renameOp:];
-[FI_TBaseBrowserViewController startEditingWithNode:renameOp:];
-[FI_TBaseBrowserViewController stopEditing:];
-[FI_TBaseBrowserViewController titleOfNode:didChangeTo:renameOp:];
-[FI_TBaseBrowserViewController updateSTFEditorLocation];
-[FI_TBaseBrowserViewController finishedShrinkToFitTextAboutToOpen:forNode:];
-[FI_TBaseBrowserViewController selectionChanged];
-[FI_TBaseBrowserViewController selectedNodesCount];
-[FI_TBaseBrowserViewController getSelectedNodes:];
-[FI_TBaseBrowserViewController updateOrderedSelection];
-[FI_TBaseBrowserViewController getSelectedNodes:upTo:];
-[FI_TBaseBrowserViewController getSelectedNodesFromView:upTo:];
-[FI_TBaseBrowserViewController setSelectedNodes:byExtendingSelection:];
-[FI_TBaseBrowserViewController selectedNodesCountInFocus];
-[FI_TBaseBrowserViewController getSelectedNodesInFocus:];
-[FI_TBaseBrowserViewController getSelectedNodesInFocus:upTo:];
-[FI_TBaseBrowserViewController getTargetSelection:includeTarget:];
-[FI_TBaseBrowserViewController getTargetSelection:includeTarget:upTo:];
-[FI_TBaseBrowserViewController getSelectedNodesForQuickLook:includeTarget:];
-[FI_TBaseBrowserViewController getSelectedNodesForQuickLook:includeTarget:upTo:];
-[FI_TBaseBrowserViewController selectNodesNowOrLater:];
-[FI_TBaseBrowserViewController selectNodesForTask:startEditing:];
-[FI_TBaseBrowserViewController selectAllNodes];
-[FI_TBaseBrowserViewController deselectAllNodes];
-[FI_TBaseBrowserViewController revealNodes:select:];
-[FI_TBaseBrowserViewController selectContextMenuTargetNodesForCommand:];
-[FI_TBaseBrowserViewController typeSelectEvent:atTime:];
-[FI_TBaseBrowserViewController clearTypeSelectBuffer];
-[FI_TBaseBrowserViewController isTypeSelectInProgressWithTime:];
-[FI_TBaseBrowserViewController handleUnicodeTextInput:atTime:];
-[FI_TBaseBrowserViewController shouldTypeSelectForEvent:withCurrentSearchString:];
-[FI_TBaseBrowserViewController typeSelectCandidateNodes];
-[FI_TBaseBrowserViewController nextNodeInViewAfter:];
-[FI_TBaseBrowserViewController typeSelectGetSelectedNodes:];
-[FI_TBaseBrowserViewController typeSelectNode:];
-[FI_TBaseBrowserViewController getDropTargetNode:fromDraggingInfo:inDropTargetView:];
-[FI_TBaseBrowserViewController handleKeyDown:currentKey:];
-[FI_TBaseBrowserViewController handleQuickLookWithEvent:];
-[FI_TBaseBrowserViewController getQuickLookNodes:];
-[FI_TBaseBrowserViewController filterQuickLookNodes:originalNodes:nodesToPreview:allowFolders:];
-[FI_TBaseBrowserViewController quickLookHandleEvent:];
-[FI_TBaseBrowserViewController zoomImageForNode:contentRect:];
-[FI_TBaseBrowserViewController quickLookSharedPreviewView];
-[FI_TBaseBrowserViewController openQuickLookNode:];
-[FI_TBaseBrowserViewController togglePreviewPanelWithFullScreen:];
-[FI_TBaseBrowserViewController openPreviewPanelInFullScreen:];
-[FI_TBaseBrowserViewController closePreviewPanel];
-[FI_TBaseBrowserViewController updatePreviewPanel];
-[FI_TBaseBrowserViewController becomeActiveQLWindowController];
-[FI_TBaseBrowserViewController resignActiveQLWindowController];
-[FI_TBaseBrowserViewController isActiveQLWindowController];
-[FI_TBaseBrowserViewController beginDraggingNodes:mouseDownEvent:];
-[FI_TBaseBrowserViewController beginDraggingNodes:mouseDownEvent:dragSourceView:];
-[FI_TBaseBrowserViewController draggingSession:sourceOperationMaskForDraggingContext:];
-[FI_TBaseBrowserViewController draggingSession:endedAtPoint:operation:];
-[FI_TBaseBrowserViewController ignoreModifierKeysForDraggingSession:];
-[FI_TBaseBrowserViewController draggedTypesForDropTargetView:];
-[FI_TBaseBrowserViewController configureDraggedTypes];
-[FI_TBaseBrowserViewController configureModifierFlagsEventMonitor];
-[FI_TBaseBrowserViewController tearDownModifierFlagsMonitor];
-[FI_TBaseBrowserViewController allowsDraggingFilesIn];
-[FI_TBaseBrowserViewController setAllowsDraggingFilesIn:];
-[FI_TBaseBrowserViewController draggingEntered:dropTargetView:];
-[FI_TBaseBrowserViewController draggingExited:dropTargetView:];
-[FI_TBaseBrowserViewController draggingEnded:dropTargetView:];
-[FI_TBaseBrowserViewController performDragOperation:dropTargetView:];
-[FI_TBaseBrowserViewController waitingForThumbnailForNode:];
-[FI_TBaseBrowserViewController updateDraggingItemsForDrag:dropTargetView:];
-[FI_TBaseBrowserViewController updateDraggingItemsForDrag:dropTargetView:nodesToUpdate:];
-[FI_TBaseBrowserViewController nodeForDraggingItem:];
-[FI_TBaseBrowserViewController dragOperationWhenMovingInsideTargetAndCheckingModifiers];
-[FI_TBaseBrowserViewController dragFlockingImageComponentsForNode:dropTargetView:];
-[FI_TBaseBrowserViewController dragFlockingFrameSizeForDropTargetView:];
-[FI_TBaseBrowserViewController dragFlockingFrameForNode:dropTargetView:];
-[FI_TBaseBrowserViewController dragFlockingFrameForDraggingItem:dropTargetView:mouseLocationInView:];
-[FI_TBaseBrowserViewController getSelectionForServices:];
-[FI_TBaseBrowserViewController validateImportFromDevice];
-[FI_TBaseBrowserViewController validRequestorForSendType:returnType:];
-[FI_TBaseBrowserViewController writeSelectionToPasteboard:types:];
-[FI_TBaseBrowserViewController cmdShare:];
-[FI_TBaseBrowserViewController validateShare:];
-[FI_TBaseBrowserViewController shareWithSharingService:];
-[FI_TBaseBrowserViewController setAnchoringViewForSharingService:];
-[FI_TBaseBrowserViewController anchoringViewForSharingService];
-[FI_TBaseBrowserViewController cmdShareFromToolbarItem:];
-[FI_TBaseBrowserViewController sharingService:sourceFrameOnScreenForShareItem:];
-[FI_TBaseBrowserViewController sharingService:transitionImageForShareItem:contentRect:];
-[FI_TBaseBrowserViewController sharingService:sourceWindowForShareItems:sharingContentScope:];
-[FI_TBaseBrowserViewController sharingServicePicker:delegateForSharingService:];
-[FI_TBaseBrowserViewController sharingService:willShareItems:];
-[FI_TBaseBrowserViewController sharingServicePicker:didChooseSharingService:];
-[FI_TBaseBrowserViewController anchoringViewForSharingService:showRelativeToRect:preferredEdge:];
-[FI_TBaseBrowserViewController frameForNode:];
-[FI_TBaseBrowserViewController globalFrameForNode:];
-[FI_TBaseBrowserViewController iconFrameForNode:];
-[FI_TBaseBrowserViewController globalIconFrameForNode:];
-[FI_TBaseBrowserViewController zoomRectForNode:];
-[FI_TBaseBrowserViewController globalZoomRectForNode:];
-[FI_TBaseBrowserViewController popoverAnchorViewForNode:];
-[FI_TBaseBrowserViewController getCommandTarget:outNodes:];
-[FI_TBaseBrowserViewController getCommandTarget:outNodes:upTo:];
-[FI_TBaseBrowserViewController commandValidationTarget:];
-[FI_TBaseBrowserViewController commandValidationTarget:isPartial:];
-[FI_TBaseBrowserViewController commandTarget:upTo:];
-[FI_TBaseBrowserViewController commandTarget:];
-[FI_TBaseBrowserViewController pendingNodesToSelectUpTo:];
-[FI_TBaseBrowserViewController attemptToSelectPendingNodes];
-[FI_TBaseBrowserViewController groupingByTag];
-[FI_TBaseBrowserViewController canHaveRedundantReplicaNodes];
-[FI_TBaseBrowserViewController includeTargetForCommandSelector:];
-[FI_TBaseBrowserViewController validateMenuItem:];
-[FI_TBaseBrowserViewController selectAll:];
-[FI_TBaseBrowserViewController validateSelectAll:];
-[FI_TBaseBrowserViewController cmdDeselectAll:];
-[FI_TBaseBrowserViewController validateDeselectAll:];
-[FI_TBaseBrowserViewController handleDuplicateCommand:exactly:];
-[FI_TBaseBrowserViewController validateDuplicate:];
-[FI_TBaseBrowserViewController cmdDuplicate:];
-[FI_TBaseBrowserViewController validateDeleteImmediately:];
-[FI_TBaseBrowserViewController cmdDeleteImmediately:];
-[FI_TBaseBrowserViewController validateMoveToTrash:];
-[FI_TBaseBrowserViewController cmdMoveToTrash:];
-[FI_TBaseBrowserViewController validateMoveToTrashFromToolbar:];
-[FI_TBaseBrowserViewController cmdMoveToTrashFromToolbar:];
-[FI_TBaseBrowserViewController validateDownloadNow:];
-[FI_TBaseBrowserViewController cmdDownloadNow:];
-[FI_TBaseBrowserViewController validateRemoveDownload:];
-[FI_TBaseBrowserViewController cmdRemoveDownload:];
-[FI_TBaseBrowserViewController validatePinItems:];
-[FI_TBaseBrowserViewController cmdPinItems:];
-[FI_TBaseBrowserViewController handleMoveToTrashOrPutBackCommand:];
-[FI_TBaseBrowserViewController handleMoveToTrashCommand:immediately:];
-[FI_TBaseBrowserViewController validateRemoveTag:];
-[FI_TBaseBrowserViewController cmdRemoveTag:];
-[FI_TBaseBrowserViewController validateRemoveAllTags:];
-[FI_TBaseBrowserViewController cmdRemoveAllTags:];
-[FI_TBaseBrowserViewController validateToggleFavoriteTag:];
-[FI_TBaseBrowserViewController cmdToggleFavoriteTag:];
-[FI_TBaseBrowserViewController handleValidateEditTags:];
-[FI_TBaseBrowserViewController wellPositionedNodeFromNodes:];
-[FI_TBaseBrowserViewController handleCmdEditTags:];
-[FI_TBaseBrowserViewController showingTagsPopover:];
-[FI_TBaseBrowserViewController handleValidateOpen:];
-[FI_TBaseBrowserViewController commonValidateOpen:];
-[FI_TBaseBrowserViewController validateOpen:];
-[FI_TBaseBrowserViewController cmdOpen:];
-[FI_TBaseBrowserViewController validateOpenParentCommon:];
-[FI_TBaseBrowserViewController validateOpenParent:];
-[FI_TBaseBrowserViewController cmdOpenParent:];
-[FI_TBaseBrowserViewController validateQuickLookWithNodes:];
-[FI_TBaseBrowserViewController validateQuickLook:];
-[FI_TBaseBrowserViewController cmdQuickLook:];
-[FI_TBaseBrowserViewController validateSortBy:];
-[FI_TBaseBrowserViewController cmdSortBy:];
-[FI_TBaseBrowserViewController validateArrange:];
-[FI_TBaseBrowserViewController cmdArrange:];
-[FI_TBaseBrowserViewController validateSetLabel:];
-[FI_TBaseBrowserViewController cmdSetLabel:];
-[FI_TBaseBrowserViewController cmdSetLabel0:];
-[FI_TBaseBrowserViewController commonSetLabel:];
-[FI_TBaseBrowserViewController cmdSetLabel1:];
-[FI_TBaseBrowserViewController cmdSetLabel2:];
-[FI_TBaseBrowserViewController cmdSetLabel3:];
-[FI_TBaseBrowserViewController cmdSetLabel4:];
-[FI_TBaseBrowserViewController cmdSetLabel5:];
-[FI_TBaseBrowserViewController cmdSetLabel6:];
-[FI_TBaseBrowserViewController cmdSetLabel7:];
-[FI_TBaseBrowserViewController cmdSetTagColor:];
-[FI_TBaseBrowserViewController commonRemoveLabel:];
-[FI_TBaseBrowserViewController cmdRemoveLabel1:];
-[FI_TBaseBrowserViewController cmdRemoveLabel2:];
-[FI_TBaseBrowserViewController cmdRemoveLabel3:];
-[FI_TBaseBrowserViewController cmdRemoveLabel4:];
-[FI_TBaseBrowserViewController cmdRemoveLabel5:];
-[FI_TBaseBrowserViewController cmdRemoveLabel6:];
-[FI_TBaseBrowserViewController cmdRemoveLabel7:];
-[FI_TBaseBrowserViewController validateRename:];
-[FI_TBaseBrowserViewController cmdRename:];
-[FI_TBaseBrowserViewController iconSize];
-[FI_TBaseBrowserViewController textSize];
-[FI_TBaseBrowserViewController showIconPreview];
-[FI_TBaseBrowserViewController setShowIconPreview:];
-[FI_TBaseBrowserViewController isEditingTags];
-[FI_TBaseBrowserViewController isTornDown];
-[FI_TBaseBrowserViewController setTornDown:];
-[FI_TBaseBrowserViewController nodeToDoubleClick];
-[FI_TBaseBrowserViewController setNodeToDoubleClick:];
-[FI_TBaseBrowserViewController isDarkBackground];

@end

@interface FI_TBaseCollectionViewController : FI_TBrowserViewController <NSCollectionViewDelegate, NSCollectionViewDataSourcePrivate, TCollectionViewDelegateProtocol> {
    /* instance variables */
    Q _pendingNodeToPropertiesToUpdateIndex;
    {unordered_map<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > >, std::__1::hash<unsigned long>, std::__1::equal_to<unsigned long>, std::__1::allocator<std::__1::pair<const unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > > > >="__table_"{__hash_table<std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, std::__1::__unordered_map_hasher<unsigned long, std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, std::__1::hash<unsigned long>, true>, std::__1::__unordered_map_equal<unsigned long, std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, std::__1::equal_to<unsigned long>, true>, std::__1::allocator<std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > > > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<unsigned long, std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, std::__1::hash<unsigned long>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<unsigned long, std::__1::__hash_value_type<unsigned long, std::__1::unordered_map<TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::unordered_set<unsigned int, std::__1::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > > > > >, std::__1::equal_to<unsigned long>, true> >="__value_"f}}} _pendingNodeToPropertiesToUpdateMaps;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _sizeChangedObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _selectionIndexPathsObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _windowFirstResponderObserver;
    B _useActiveAppearance;
    B _supportsPrefetching;
    B _selectionChanged;
    i _selectionCoalescing;
}

@property (TB,N,V_useActiveAppearance) useActiveAppearance;
@property (TB,N,V_supportsPrefetching) supportsPrefetching;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TBaseCollectionViewController initCommon];
-[FI_TBaseCollectionViewController viewLoaded];
-[FI_TBaseCollectionViewController aboutToTearDown];
-[FI_TBaseCollectionViewController nibName];
-[FI_TBaseCollectionViewController collectionView];
-[FI_TBaseCollectionViewController itemIdentifier];
-[FI_TBaseCollectionViewController registerCollectionViewItemClassOrNib];
-[FI_TBaseCollectionViewController configureCollectionViewItem:forNode:];
-[FI_TBaseCollectionViewController isKeepArranged];
-[FI_TBaseCollectionViewController isLTRLocalization];
-[FI_TBaseCollectionViewController nodeAtIndex:];
-[FI_TBaseCollectionViewController indexForNode:];
-[FI_TBaseCollectionViewController nodeForIndexPath:];
-[FI_TBaseCollectionViewController nodeForSectionIndex:];
-[FI_TBaseCollectionViewController nodesForIndexPaths:upTo:];
-[FI_TBaseCollectionViewController nodeAtEventPoint:];
-[FI_TBaseCollectionViewController indexPathForNode:];
-[FI_TBaseCollectionViewController indexPathsForNodes:upTo:];
-[FI_TBaseCollectionViewController setUseActiveAppearance:];
-[FI_TBaseCollectionViewController setSupportsPrefetching:];
-[FI_TBaseCollectionViewController viewStyle];
-[FI_TBaseCollectionViewController itemCount];
-[FI_TBaseCollectionViewController getVisibleNodes:];
-[FI_TBaseCollectionViewController nodeIsSelected:];
-[FI_TBaseCollectionViewController nodeAtPoint:includeTarget:];
-[FI_TBaseCollectionViewController browserViewDidMoveToWindow];
-[FI_TBaseCollectionViewController selectedNodesCount];
-[FI_TBaseCollectionViewController getSelectedNodesFromView:upTo:];
-[FI_TBaseCollectionViewController setSelectedNodes:byExtendingSelection:];
-[FI_TBaseCollectionViewController setSelectedNodeIfAllowed:];
-[FI_TBaseCollectionViewController nextNodeInViewAfter:];
-[FI_TBaseCollectionViewController selectAllNodes];
-[FI_TBaseCollectionViewController deselectAllNodes];
-[FI_TBaseCollectionViewController revealNodes:select:];
-[FI_TBaseCollectionViewController selectionIndexPathsChanged:];
-[FI_TBaseCollectionViewController frameForNode:];
-[FI_TBaseCollectionViewController frameForSection:];
-[FI_TBaseCollectionViewController popoverAnchorViewForNode:];
-[FI_TBaseCollectionViewController dataSourceChanged_buildRemove:::::];
-[FI_TBaseCollectionViewController dataSourceChanged_buildInsert::::];
-[FI_TBaseCollectionViewController dataSourceChanged_buildMove:::];
-[FI_TBaseCollectionViewController dataSourceChanged_buildPropChanged:::];
-[FI_TBaseCollectionViewController dataSourceChanged:];
-[FI_TBaseCollectionViewController dataSourceItemsDidChange:];
-[FI_TBaseCollectionViewController performBatchUpdatesCompletionHandler::::::];
-[FI_TBaseCollectionViewController shouldRevealSelection:];
-[FI_TBaseCollectionViewController sectionsWillBeReloaded:];
-[FI_TBaseCollectionViewController startSelectionCoalescing:];
-[FI_TBaseCollectionViewController endSelectionCoalescing:];
-[FI_TBaseCollectionViewController selectionChanged];
-[FI_TBaseCollectionViewController prefetchIconsForNewlyInsertedNodes:];
-[FI_TBaseCollectionViewController aboutToRemoveNodes:];
-[FI_TBaseCollectionViewController insertOrResortIndexOffset];
-[FI_TBaseCollectionViewController prefetchIconsForNodes:];
-[FI_TBaseCollectionViewController selectFirstIconFromDirection:];
-[FI_TBaseCollectionViewController firstNodeToSelectFromDirection:];
-[FI_TBaseCollectionViewController moveToEndOfDocument:];
-[FI_TBaseCollectionViewController moveToBeginningOfDocument:];
-[FI_TBaseCollectionViewController handleMouseDown:];
-[FI_TBaseCollectionViewController handleMouseDragged:];
-[FI_TBaseCollectionViewController handleMouseUp:];
-[FI_TBaseCollectionViewController handleKeyDown:currentKey:];
-[FI_TBaseCollectionViewController collectionView:numberOfChildrenOfRepresentedObject:];
-[FI_TBaseCollectionViewController collectionView:child:ofRepresentedObject:];
-[FI_TBaseCollectionViewController collectionView:itemForRepresentedObject:atIndexPath:];
-[FI_TBaseCollectionViewController collectionView:numberOfItemsInSection:];
-[FI_TBaseCollectionViewController collectionView:itemForRepresentedObjectAtIndexPath:];
-[FI_TBaseCollectionViewController numberOfSectionsInCollectionView:];
-[FI_TBaseCollectionViewController collectionView:validateDrop:proposedIndexPath:dropOperation:];
-[FI_TBaseCollectionViewController collectionView:acceptDrop:indexPath:dropOperation:];
-[FI_TBaseCollectionViewController collectionView:didEndDisplayingItem:forRepresentedObjectAtIndexPath:];
-[FI_TBaseCollectionViewController thumbnailTargetNodeForNode:];
-[FI_TBaseCollectionViewController thumbnailTargetNode];
-[FI_TBaseCollectionViewController thumbnailTargetNodeFromContainerNode:];
-[FI_TBaseCollectionViewController invalidateThumbnailForKeyNodes:];
-[FI_TBaseCollectionViewController draggingEntered:dropTargetView:];
-[FI_TBaseCollectionViewController draggingUpdated:dropTargetView:];
-[FI_TBaseCollectionViewController updateDraggingItemsForDrag:dropTargetView:];
-[FI_TBaseCollectionViewController prepareForDragOperation:dropTargetView:];
-[FI_TBaseCollectionViewController performDragOperation:dropTargetView:];
-[FI_TBaseCollectionViewController concludeDragOperation:dropTargetView:];
-[FI_TBaseCollectionViewController draggingExited:dropTargetView:];
-[FI_TBaseCollectionViewController draggingEnded:dropTargetView:];
-[FI_TBaseCollectionViewController makeDragImageIconViewForNode:];
-[FI_TBaseCollectionViewController dragFlockLabelImageForNode:outFrame:inView:];
-[FI_TBaseCollectionViewController dragFlockIconImageForNode:atIconSize:inView:];
-[FI_TBaseCollectionViewController makeDragImageForNode:forTitle:outFrame:];
-[FI_TBaseCollectionViewController makeCompleteDragImageForNode:outOffset:];
-[FI_TBaseCollectionViewController draggingSession:endedAtPoint:operation:];
-[FI_TBaseCollectionViewController validateDrop:proposedIndexPath:dropOperation:dropTargetNode:outDropTargetNodeAcceptsDrop:];
-[FI_TBaseCollectionViewController receiveDrop:draggingInfo:];
-[FI_TBaseCollectionViewController useActiveAppearance];
-[FI_TBaseCollectionViewController supportsPrefetching];

@end

@interface FI_TBaseInfoWindowViewController : FI_TViewController <TMarkTornDown> {
    /* instance variables */
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _targetNodes;
    {TNSRef<NSArray<FI_IPropertyValueController *>, void>="fRef"@"NSArray"} _valueControllers;
    {TRef<NSObject<OS_dispatch_queue> *, TRetainReleasePolicy<dispatch_queue_t> >="fRef"@"NSObject<OS_dispatch_queue>"} _prefetchValuesQueue;
    B _isTornDown;
}

@property (T@"NSArray",&,D,N) valueControllers;
@property (TB,GisTornDown,V_isTornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TBaseInfoWindowViewController controller];

/* instance methods */
-[FI_TBaseInfoWindowViewController viewLoaded];
-[FI_TBaseInfoWindowViewController aboutToTearDown];
-[FI_TBaseInfoWindowViewController loadValueControllers];
-[FI_TBaseInfoWindowViewController valueControllers];
-[FI_TBaseInfoWindowViewController setValueControllers:];
-[FI_TBaseInfoWindowViewController targetNodes];
-[FI_TBaseInfoWindowViewController setTargetNodes:];
-[FI_TBaseInfoWindowViewController targetNodesChanging];
-[FI_TBaseInfoWindowViewController targetNodesChanged];
-[FI_TBaseInfoWindowViewController prefetchValues:];
-[FI_TBaseInfoWindowViewController refresh];
-[FI_TBaseInfoWindowViewController notificationOptionsForNodes:];
-[FI_TBaseInfoWindowViewController bulkNodesChanged:];
-[FI_TBaseInfoWindowViewController bulkNodesDeleted:];
-[FI_TBaseInfoWindowViewController nodesGoingAway:];
-[FI_TBaseInfoWindowViewController nodeMDAttributeChanged:attributes:isDisplayAttributes:];
-[FI_TBaseInfoWindowViewController isTornDown];
-[FI_TBaseInfoWindowViewController setTornDown:];

@end

@interface FI_TBasicImageView : FI_TUpdateLayerView <NSAccessibilityImage> {
    /* instance variables */
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _imageForDrawing;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _imageForComparison;
    B _isDimmed;
    {TNSRef<NSArray<CAFilter *>, void>="fRef"@"NSArray"} _dimmedFilters;
    B _acceptsFirstMouse;
    {TriStateBool="fState"i} _animatingFrameSizeLarger;
    Q _animatingFrameSizeCount;
}

@property (T@"NSImage",&,D,N) image;
@property (TB,N,GisDimmed,V_isDimmed) dimmed;
@property (TB,V_acceptsFirstMouse) acceptsFirstMouse;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TBasicImageView initCommon];
-[FI_TBasicImageView acceptsFirstMouse:];
-[FI_TBasicImageView image];
-[FI_TBasicImageView setImage:];
-[FI_TBasicImageView updateImageSize:forceRedraw:];
-[FI_TBasicImageView viewDidChangeBackingProperties];
-[FI_TBasicImageView hitTest:];
-[FI_TBasicImageView pointInOpaquePixels:];
-[FI_TBasicImageView intersectsOpaquePixels:];
-[FI_TBasicImageView setDimmed:];
-[FI_TBasicImageView setNeedsDisplayInRect:];
-[FI_TBasicImageView setFrameOrBoundsSizeHelper:oldSize:sizeChangerBlock:];
-[FI_TBasicImageView _setSuperBoundsSize:];
-[FI_TBasicImageView _setSuperFrameSize:];
-[FI_TBasicImageView setFrameSize:];
-[FI_TBasicImageView setBoundsSize:];
-[FI_TBasicImageView dimmedFilters];
-[FI_TBasicImageView viewDidChangeEffectiveAppearance];
-[FI_TBasicImageView updateLayer];
-[FI_TBasicImageView accessibilityRole];
-[FI_TBasicImageView accessibilityRoleDescription];
-[FI_TBasicImageView accessibilityLabel];
-[FI_TBasicImageView accessibilityEnabled];
-[FI_TBasicImageView accessibilityHitTest:];
-[FI_TBasicImageView isDimmed];
-[FI_TBasicImageView acceptsFirstMouse];
-[FI_TBasicImageView setAcceptsFirstMouse:];

@end

@interface FI_TBrowserColumnView : _NSBrowserColumnView

@end

@interface FI_TBrowserContainerController : FI_TViewController <TNodeObserverProtocol, TMarkTornDown, TTagColumnTableViewControllerDelegate> {
    /* instance variables */
    B _containerIsBeingCreated;
    B _browserViewIsBeingCreated;
    B _browserViewIsBeingDestroyed;
    B _switchingViewStyleBeforeRecreatingBrowserView;
    B _isTornDown;
    {TNSWeakPtr<NSObject<BrowserContainerDelegate,BrowserContainerSearching,BrowserContainerTargeting>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
    {TNSRef<FI_TBrowserViewController, void>="fRef"@"FI_TBrowserViewController"} _browserViewController;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _targetPath;
    {shared_ptr<TNodeObserverCocoaBridge>="__ptr_"^{TNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _targetPathObserver;
    B _targetNodeIsBrowsable;
    {TNSRef<FI_TNodeViewSettings, void>="fRef"@"FI_TNodeViewSettings"} _viewSettings;
    {TNSRef<FI_TBrowserViewDataSource, void>="fRef"@"FI_TBrowserViewDataSource"} _dataSource;
    @"NSViewController" _bannerViewController;
    {TNSRef<FI_TBrowserViewSwitchAnimator, void>="fRef"@"FI_TBrowserViewSwitchAnimator"} _viewSwitchAnimator;
    B _isSwitchingViewStyle;
    {TNSRef<FI_TWindowHistory, void>="fRef"@"FI_TWindowHistory"} _history;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _springRememberedTargetPath;
    i _springRememberedViewStyle;
    Q _itemCount;
    Q _selectedNodesCount;
    i _viewStyle;
    i _previousViewStyleSeenByDelegates;
    i _defaultViewStyle;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _initialTarget;
    B _forceSetTargetPath;
    B _targetIsPopulated;
    i _groupBy;
    B _binding;
    B _doNotResetFirstResponder;
    B _isPopulationInProgress;
    B _isSearchInProgress;
    B _smartDiscardTargetIsStored;
    B _smartDiscardRebuildView;
    i _smartDiscardSearchAction;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _smartDiscardTargetPath;
    i _smartDiscardViewStyle;
    {shared_ptr<TNodeObserverCocoaBridge>="__ptr_"^{TNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _publishedFolderNodeObserver;
    Q _serialID;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _suggestionsScopeQuery;
    B _usesSuggestions;
    {TNSRef<NSTimer, void>="fRef"@"NSTimer"} _loadingUIStartTimer;
    {TNSRef<NSTimer, void>="fRef"@"NSTimer"} _loadingUIEndCheckTimer;
    B _wantToShowLoadingUI;
    {TNSRef<FI_TContainerLayoutManager, void>="fRef"@"FI_TContainerLayoutManager"} _containerLayoutManager;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _iCloudOverQuotaChangedObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _viewDidMoveToWindowObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _dataSourceBusyObserver;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _groupByBinder;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _selectedNodesCountBinder;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _itemCountBinder;
    {TNSRef<FI_TSidebarSplitViewController, void>="fRef"@"FI_TSidebarSplitViewController"} _sidebarSplitViewController;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _isSidebarCollapsedObserver;
    B _showSidebar;
    B _flushDataSourceAllowed;
}

@property (T@"FI_TContainerLayoutManager",&,D,N) containerLayoutManager;
@property (TB,R,N,V_containerIsBeingCreated) containerIsBeingCreated;
@property (TB,GisTornDown,V_isTornDown) tornDown;
@property (T@"FI_TBrowserViewController",R,&,D,N) browserViewController;
@property (Ti,N) groupBy;
@property (Ti,N) viewStyle;
@property (T@"FI_TNodeViewSettings",&,N) viewSettings;
@property (TB,R,N) isTimeMachineBrowser;
@property (T@"TBackupContainerDelegate",&,D,N) backupDelegate;
@property (T@"NSObject<BrowserContainerTargeting><BrowserContainerSearching><BrowserContainerDelegate>",W,N) delegate;
@property (TB,N,V_binding) binding;
@property (TQ,N,V_itemCount) itemCount;
@property (TQ,N,V_selectedNodesCount) selectedNodesCount;
@property (TB,N,V_targetIsPopulated) targetIsPopulated;
@property (TB,N,V_isPopulationInProgress) isPopulationInProgress;
@property (TB,N,V_isSearchInProgress) isSearchInProgress;
@property (TB,N,V_flushDataSourceAllowed) flushDataSourceAllowed;
@property (Ti,N,V_smartDiscardSearchAction) smartDiscardSearchAction;
@property (Ti,N,V_defaultViewStyle) defaultViewStyle;
@property (T@"FI_TSidebarSplitViewController",R,N) sidebarSplitViewController;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TBrowserContainerController defaultFileSuggesters];
+[FI_TBrowserContainerController suggestionsFrameworkAvailable];
+[FI_TBrowserContainerController shouldForwardSelectorToViewController:];
+[FI_TBrowserContainerController instanceMethodSignatureForSelector:];
+[FI_TBrowserContainerController shouldShowPathBarForTarget:];

/* instance methods */
-[FI_TBrowserContainerController delegate];
-[FI_TBrowserContainerController setDelegate:];
-[FI_TBrowserContainerController browserViewController];
-[FI_TBrowserContainerController viewDidSyncToDataSource:];
-[FI_TBrowserContainerController viewDidFullyPopulate];
-[FI_TBrowserContainerController viewSettings];
-[FI_TBrowserContainerController setViewSettings:];
-[FI_TBrowserContainerController sortBy];
-[FI_TBrowserContainerController shouldShowRecents];
-[FI_TBrowserContainerController shouldSortInIncreasingOrderForSortBy:];
-[FI_TBrowserContainerController shouldSortFoldersFirstForSortBy:groupBy:];
-[FI_TBrowserContainerController calculatedGroupBy];
-[FI_TBrowserContainerController shouldCheckChildrenForTags];
-[FI_TBrowserContainerController drawCompletelyIntoBackBuffer];
-[FI_TBrowserContainerController hideOverlayScrollers];
-[FI_TBrowserContainerController searchTarget];
-[FI_TBrowserContainerController savedSearchTarget];
-[FI_TBrowserContainerController searchSliceController];
-[FI_TBrowserContainerController usesSuggestions];
-[FI_TBrowserContainerController configureSuggestions];
-[FI_TBrowserContainerController configureSearchBannerSettingTarget:];
-[FI_TBrowserContainerController showScopeBar];
-[FI_TBrowserContainerController searchFieldCancel];
-[FI_TBrowserContainerController updateQueryWithScopeIndex:clearContent:];
-[FI_TBrowserContainerController updateSearchTarget:];
-[FI_TBrowserContainerController defaultSearchScope];
-[FI_TBrowserContainerController targetToSearch:];
-[FI_TBrowserContainerController resetHistory];
-[FI_TBrowserContainerController groupBy];
-[FI_TBrowserContainerController setGroupBy:];
-[FI_TBrowserContainerController resolveReplicaNodesInTargetPath];
-[FI_TBrowserContainerController reloadGroupView];
-[FI_TBrowserContainerController viewStyle];
-[FI_TBrowserContainerController sidebarSplitViewController];
-[FI_TBrowserContainerController containerLayoutManager];
-[FI_TBrowserContainerController setContainerLayoutManager:];
-[FI_TBrowserContainerController canDuplicateItems];
-[FI_TBrowserContainerController canRenameItems];
-[FI_TBrowserContainerController canMoveItemsToTrash];
-[FI_TBrowserContainerController canSelectNode:];
-[FI_TBrowserContainerController allowsMultipleSelection];
-[FI_TBrowserContainerController canClickDimmedNodes];
-[FI_TBrowserContainerController clickedOnDisabledNode:];
-[FI_TBrowserContainerController canShare];
-[FI_TBrowserContainerController shouldEnableShareButton];
-[FI_TBrowserContainerController tearDownAccessoryViews];
-[FI_TBrowserContainerController configureBrowserView:];
-[FI_TBrowserContainerController bindViewSettings];
-[FI_TBrowserContainerController unbindViewSettings];
-[FI_TBrowserContainerController commonFinishInitialization:];
-[FI_TBrowserContainerController tearDownPersistentViews];
-[FI_TBrowserContainerController bannerIsVisible];
-[FI_TBrowserContainerController sidebarDidChangeVisibility:];
-[FI_TBrowserContainerController configureBanner];
-[FI_TBrowserContainerController pathBarIsVisible];
-[FI_TBrowserContainerController configurePathBar:];
-[FI_TBrowserContainerController setPathBarTarget];
-[FI_TBrowserContainerController targetIsUnsavedSmartFolder];
-[FI_TBrowserContainerController targetIsEditedSmartFolder];
-[FI_TBrowserContainerController searchFieldText];
-[FI_TBrowserContainerController tryFocusingSearchField];
-[FI_TBrowserContainerController searchScopeName];
-[FI_TBrowserContainerController shouldUseSuggestions];
-[FI_TBrowserContainerController searchSlicesAreVisible];
-[FI_TBrowserContainerController searchDidBeginWithScopes:selectedScopeIndex:];
-[FI_TBrowserContainerController searchWasChanged];
-[FI_TBrowserContainerController cmdBack:];
-[FI_TBrowserContainerController cmdForward:];
-[FI_TBrowserContainerController history];
-[FI_TBrowserContainerController cmdGotoHistoryPosition:];
-[FI_TBrowserContainerController newTargetPathForNode:existingPath:];
-[FI_TBrowserContainerController isBackupBrowser];
-[FI_TBrowserContainerController isSnapshotImageBrowser];
-[FI_TBrowserContainerController isTimeMachineBrowser];
-[FI_TBrowserContainerController snapshotNode];
-[FI_TBrowserContainerController adjustWindowProxyNode:];
-[FI_TBrowserContainerController originalNodeForNode:];
-[FI_TBrowserContainerController liveViewSettingsNodeForNode:];
-[FI_TBrowserContainerController targetForOriginalNode:];
-[FI_TBrowserContainerController nodeIsInICloud:allowQueryHits:];
-[FI_TBrowserContainerController cloudDocsNodeForNode:];
-[FI_TBrowserContainerController cloudLibrariesContainer];
-[FI_TBrowserContainerController targetHasCloudLibraries];
-[FI_TBrowserContainerController isCloudDesktopOrDocumentsDescendantNode:];
-[FI_TBrowserContainerController isCloudDesktopOrDocumentsNode:];
-[FI_TBrowserContainerController iCloudNodeIsUserVisible:];
-[FI_TBrowserContainerController nodeIsAnICloudRoot:];
-[FI_TBrowserContainerController cloudFolderTypeForNode:];
-[FI_TBrowserContainerController cloudContainerForNode:];
-[FI_TBrowserContainerController titleForICloudContainer:];
-[FI_TBrowserContainerController mobileDocumentsFolderForNode:];
-[FI_TBrowserContainerController isTheICloudNode:];
-[FI_TBrowserContainerController theICloudNode];
-[FI_TBrowserContainerController mapToUserVisibleCloudLocation:];
-[FI_TBrowserContainerController popupPathForNode:];
-[FI_TBrowserContainerController pathPrettyStringForNode:];
-[FI_TBrowserContainerController parentNodeToOpen:];
-[FI_TBrowserContainerController isLoadingUIInProgress];
-[FI_TBrowserContainerController setIsPopulationInProgress:];
-[FI_TBrowserContainerController shouldShowLoadingUI];
-[FI_TBrowserContainerController stopLoadingUIStartTimer];
-[FI_TBrowserContainerController stopLoadingUIEndCheckTimer];
-[FI_TBrowserContainerController checkLoadingUIEnd];
-[FI_TBrowserContainerController startLoadingUI];
-[FI_TBrowserContainerController configureLoadingUI:];
-[FI_TBrowserContainerController forwardingTargetForSelector:];
-[FI_TBrowserContainerController respondsToSelector:];
-[FI_TBrowserContainerController initCommon];
-[FI_TBrowserContainerController initWithWindowState:targetPath:containerLayoutManager:containerDelegate:];
-[FI_TBrowserContainerController viewLoaded];
-[FI_TBrowserContainerController _viewControllerSupports10_10Features];
-[FI_TBrowserContainerController viewDidAppear];
-[FI_TBrowserContainerController isDesktop];
-[FI_TBrowserContainerController viewStyleFromState:];
-[FI_TBrowserContainerController windowState];
-[FI_TBrowserContainerController containerState:];
-[FI_TBrowserContainerController currentSearchFieldState];
-[FI_TBrowserContainerController setCurrentSearchFieldState:];
-[FI_TBrowserContainerController nodeViewSettings];
-[FI_TBrowserContainerController viewContentChanged];
-[FI_TBrowserContainerController lockOverlayScrollersToHiddenState];
-[FI_TBrowserContainerController unlockOverlayScrollerState];
-[FI_TBrowserContainerController unlockOverlayScrollerStateOnMainThread];
-[FI_TBrowserContainerController addToHistory:windowState:];
-[FI_TBrowserContainerController configureContainerWithState:];
-[FI_TBrowserContainerController browserSelectionChanged];
-[FI_TBrowserContainerController getSelectedNodes:upTo:];
-[FI_TBrowserContainerController selectNodesNowOrLater:];
-[FI_TBrowserContainerController selectNodesLater:];
-[FI_TBrowserContainerController browserViewHasFocus];
-[FI_TBrowserContainerController updateSidebarSelectionForCurrentTarget];
-[FI_TBrowserContainerController completeSetTargetWithStoredValues];
-[FI_TBrowserContainerController showDiscardSmartFolderSheetForAction:target:viewStyle:rebuildView:];
-[FI_TBrowserContainerController showDiscardSmartFolderSheetForAction:];
-[FI_TBrowserContainerController alwaysOpenWithChanged];
-[FI_TBrowserContainerController retargetToNodeAndComputePath:];
-[FI_TBrowserContainerController setTargetPath:withViewStyle:rebuildView:];
-[FI_TBrowserContainerController notifyTargetPathWillChange];
-[FI_TBrowserContainerController notifyTargetPathChanged];
-[FI_TBrowserContainerController notifyViewStyleChanged];
-[FI_TBrowserContainerController setTargetPath:withViewStyle:];
-[FI_TBrowserContainerController forceSetTargetPath:withViewStyle:];
-[FI_TBrowserContainerController setTargetPath:];
-[FI_TBrowserContainerController target];
-[FI_TBrowserContainerController initialTarget];
-[FI_TBrowserContainerController targetPath];
-[FI_TBrowserContainerController isBrowsingFirmlinkTargetVolume];
-[FI_TBrowserContainerController isBrowsingSystemFolder];
-[FI_TBrowserContainerController gotoHistoryEntry:];
-[FI_TBrowserContainerController backForwardCommon:];
-[FI_TBrowserContainerController replaceUnresolvedTarget:withTarget:];
-[FI_TBrowserContainerController retargetContainerForTarget:to:];
-[FI_TBrowserContainerController openSelection];
-[FI_TBrowserContainerController openQuickLookNode:];
-[FI_TBrowserContainerController openLocation:origin:];
-[FI_TBrowserContainerController updateTargetPathObserver:newTargetPath:];
-[FI_TBrowserContainerController targetPathNodeChanged:property:];
-[FI_TBrowserContainerController targetPathNodeDeleted:];
-[FI_TBrowserContainerController targetPathNodeMoved:];
-[FI_TBrowserContainerController targetPathNodeGoingAway:];
-[FI_TBrowserContainerController targetPathAliasTargetChanged:];
-[FI_TBrowserContainerController truncateTargetPathAtNode:selectNode:];
-[FI_TBrowserContainerController sidebarTarget];
-[FI_TBrowserContainerController reduceRootedPath:];
-[FI_TBrowserContainerController windowWillStartLiveResize:];
-[FI_TBrowserContainerController windowDidEndLiveResize:];
-[FI_TBrowserContainerController inBrowseMode];
-[FI_TBrowserContainerController window];
-[FI_TBrowserContainerController configureSidebarForMode:];
-[FI_TBrowserContainerController retargetOnDeletedNode:];
-[FI_TBrowserContainerController rememberSpringState];
-[FI_TBrowserContainerController forgetSpringState];
-[FI_TBrowserContainerController receivingDrag];
-[FI_TBrowserContainerController revertToPreviousSpringState];
-[FI_TBrowserContainerController isSprungAwayFromOriginalTarget];
-[FI_TBrowserContainerController shouldShowSidebarSplitter];
-[FI_TBrowserContainerController sidebarIsVisible];
-[FI_TBrowserContainerController splitViewForToolbarAlignment];
-[FI_TBrowserContainerController shouldShowPathBarForTarget:];
-[FI_TBrowserContainerController allowsNewDocumentButton];
-[FI_TBrowserContainerController isICloud];
-[FI_TBrowserContainerController isAppCentric];
-[FI_TBrowserContainerController canBrowseNode:];
-[FI_TBrowserContainerController quickLookShouldShowOpenButtonForNode:];
-[FI_TBrowserContainerController shouldTypeSelectForEvent:withCurrentSearchString:];
-[FI_TBrowserContainerController downloadsUbiquitousContents];
-[FI_TBrowserContainerController prefetchEnableStates:];
-[FI_TBrowserContainerController allowsBrowsingPackages];
-[FI_TBrowserContainerController panelDisableNode:];
-[FI_TBrowserContainerController currentSearchField];
-[FI_TBrowserContainerController backupBrowserSnapshotPath];
-[FI_TBrowserContainerController searchFieldTextChanged];
-[FI_TBrowserContainerController configureForSearchAction:forSearchString:];
-[FI_TBrowserContainerController userSearchSlices];
-[FI_TBrowserContainerController validateMenuItem:];
-[FI_TBrowserContainerController validateMenuItem:withObject:];
-[FI_TBrowserContainerController cmdViewAsSubmenu:];
-[FI_TBrowserContainerController computeMarkForMenuItem:viewStyle:];
-[FI_TBrowserContainerController targetAllowsStandardViewStyles];
-[FI_TBrowserContainerController validateViewAsIcons:];
-[FI_TBrowserContainerController cmdViewAsIcons:];
-[FI_TBrowserContainerController validateViewAsList:];
-[FI_TBrowserContainerController cmdViewAsList:];
-[FI_TBrowserContainerController validateViewAsColumns:];
-[FI_TBrowserContainerController cmdViewAsColumns:];
-[FI_TBrowserContainerController validateToggleSidebar:];
-[FI_TBrowserContainerController cmdToggleSidebar:];
-[FI_TBrowserContainerController validateOpenSaveToggleSidebar:];
-[FI_TBrowserContainerController cmdOpenSaveToggleSidebar:];
-[FI_TBrowserContainerController browserViewControllerForTagColumn:];
-[FI_TBrowserContainerController tagColumnTableViewController:selectedTagNodeChanged:];
-[FI_TBrowserContainerController validateToggleSearchSlices:];
-[FI_TBrowserContainerController cmdToggleSearchSlices:];
-[FI_TBrowserContainerController historyChanged];
-[FI_TBrowserContainerController validateBack:];
-[FI_TBrowserContainerController validateForward:];
-[FI_TBrowserContainerController containerContentChanged];
-[FI_TBrowserContainerController windowDidChange];
-[FI_TBrowserContainerController sidebarColumnFrameInWindow:];
-[FI_TBrowserContainerController newSidebarImageForFullScreenAnimation:];
-[FI_TBrowserContainerController newSidebarImageForFullScreenAnimationInitialCoverWindow:];
-[FI_TBrowserContainerController browserViewContainer];
-[FI_TBrowserContainerController browserViewContainerController];
-[FI_TBrowserContainerController updateWindowRestoreState];
-[FI_TBrowserContainerController viewSwitchAnimator];
-[FI_TBrowserContainerController setupViewSwitchAnimator];
-[FI_TBrowserContainerController buildBrowserView:];
-[FI_TBrowserContainerController buildBrowserView:containerState:];
-[FI_TBrowserContainerController finishedInstallingContainer];
-[FI_TBrowserContainerController setViewStyle:];
-[FI_TBrowserContainerController setPreferredViewStyle:];
-[FI_TBrowserContainerController switchToViewStyle:];
-[FI_TBrowserContainerController closeContainer];
-[FI_TBrowserContainerController aboutToTearDown];
-[FI_TBrowserContainerController containerCanClose];
-[FI_TBrowserContainerController destroyBrowserView:];
-[FI_TBrowserContainerController browserDefaultsToGroupView];
-[FI_TBrowserContainerController browserClassForViewStyle:];
-[FI_TBrowserContainerController iconBrowserClassForTarget];
-[FI_TBrowserContainerController createBrowserViewWithViewStyle:containerState:];
-[FI_TBrowserContainerController flushDatasource];
-[FI_TBrowserContainerController isShowingICloudDriveContent];
-[FI_TBrowserContainerController configurePersistentViewsWithState:];
-[FI_TBrowserContainerController _sidebarSplitViewController];
-[FI_TBrowserContainerController configureAccessoryViewsForTargetChange];
-[FI_TBrowserContainerController configureAccessoryViews:];
-[FI_TBrowserContainerController nodeObserver:nodeAdded:toObservedNode:];
-[FI_TBrowserContainerController nodeObserver:nodeChanged:inObservedNode:property:];
-[FI_TBrowserContainerController nodeObserver:nodeDeleted:fromObservedNode:];
-[FI_TBrowserContainerController nodeObserver:nodeMoved:];
-[FI_TBrowserContainerController nodeObserver:nodeGoingAway:];
-[FI_TBrowserContainerController nodeObserver:aliasTargetChanged:];
-[FI_TBrowserContainerController publishedFolderListDidChange];
-[FI_TBrowserContainerController iCloudIsOverQuotaDidChange];
-[FI_TBrowserContainerController nodeIsDimmed:];
-[FI_TBrowserContainerController nodeIsExcluded:];
-[FI_TBrowserContainerController browserSplitViewController];
-[FI_TBrowserContainerController configureBrowserSplitView];
-[FI_TBrowserContainerController shouldShowTagsColumn];
-[FI_TBrowserContainerController tagsColumnIsVisible];
-[FI_TBrowserContainerController tagsColumnHasFocus];
-[FI_TBrowserContainerController configureTagsColumn:];
-[FI_TBrowserContainerController sidebarDidChangeCollapsedState:];
-[FI_TBrowserContainerController saveShowSidebarStateToPrefs];
-[FI_TBrowserContainerController containerIsBeingCreated];
-[FI_TBrowserContainerController isTornDown];
-[FI_TBrowserContainerController setTornDown:];
-[FI_TBrowserContainerController itemCount];
-[FI_TBrowserContainerController setItemCount:];
-[FI_TBrowserContainerController selectedNodesCount];
-[FI_TBrowserContainerController setSelectedNodesCount:];
-[FI_TBrowserContainerController defaultViewStyle];
-[FI_TBrowserContainerController setDefaultViewStyle:];
-[FI_TBrowserContainerController targetIsPopulated];
-[FI_TBrowserContainerController setTargetIsPopulated:];
-[FI_TBrowserContainerController smartDiscardSearchAction];
-[FI_TBrowserContainerController setSmartDiscardSearchAction:];
-[FI_TBrowserContainerController binding];
-[FI_TBrowserContainerController setBinding:];
-[FI_TBrowserContainerController isPopulationInProgress];
-[FI_TBrowserContainerController isSearchInProgress];
-[FI_TBrowserContainerController setIsSearchInProgress:];
-[FI_TBrowserContainerController flushDataSourceAllowed];
-[FI_TBrowserContainerController setFlushDataSourceAllowed:];

@end

@interface FI_TBrowserContentViewController : FI_TViewController {
    /* instance variables */
    {TNSWeakPtr<FI_TBrowserContainerController, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakBrowserContainerController;
    {TNSRef<NSMutableArray<NSLayoutConstraint *>, void>="fRef"@"NSMutableArray"} _layoutConstraints;
    {TNSRef<FI_TContainerLayoutManager, void>="fRef"@"FI_TContainerLayoutManager"} _containerLayoutManager;
}

@property (T@"FI_TContainerLayoutManager",&,N) containerLayoutManager;
@property (T@"FI_TBrowserContainerController",W,D,N) browserContainerController;

/* instance methods */
-[FI_TBrowserContentViewController aboutToTearDown];
-[FI_TBrowserContentViewController initCommon];
-[FI_TBrowserContentViewController initWithContentView:containerLayoutManager:];
-[FI_TBrowserContentViewController browserContainerController];
-[FI_TBrowserContentViewController setBrowserContainerController:];
-[FI_TBrowserContentViewController containerLayoutManager];
-[FI_TBrowserContentViewController setContainerLayoutManager:];
-[FI_TBrowserContentViewController isInBrowseMode];
-[FI_TBrowserContentViewController isStatusBarVisible];
-[FI_TBrowserContentViewController statusBarHeight];
-[FI_TBrowserContentViewController addBrowserContainerView];
-[FI_TBrowserContentViewController removeBrowserContainerView];

@end

@interface FI_TBrowserImmediateActionGestureRecognizerDelegate : NSObject <NSGestureRecognizerDelegatePrivate, NSImmediateActionGestureRecognizerDelegate, NSImmediateActionAnimationController> {
    /* instance variables */
    {unique_ptr<TBrowserImmediateActionGestureRecognizerHandlerBase, std::__1::default_delete<TBrowserImmediateActionGestureRecognizerHandlerBase> >="__ptr_"{__compressed_pair<TBrowserImmediateActionGestureRecognizerHandlerBase *, std::__1::default_delete<TBrowserImmediateActionGestureRecognizerHandlerBase> >="__value_"^{TBrowserImmediateActionGestureRecognizerHandlerBase}}} _handler;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TBrowserImmediateActionGestureRecognizerDelegate handler];
-[FI_TBrowserImmediateActionGestureRecognizerDelegate setHandler:];
-[FI_TBrowserImmediateActionGestureRecognizerDelegate _gestureRecognizer:shouldAttemptToRecognizeWithEvent:];
-[FI_TBrowserImmediateActionGestureRecognizerDelegate immediateActionRecognizerWillPrepare:];
-[FI_TBrowserImmediateActionGestureRecognizerDelegate immediateActionRecognizerWillBeginAnimation:];
-[FI_TBrowserImmediateActionGestureRecognizerDelegate immediateActionRecognizerDidCancelAnimation:];
-[FI_TBrowserImmediateActionGestureRecognizerDelegate immediateActionRecognizerDidCompleteAnimation:];

@end

@interface FI_TBrowserSplitViewController : NSSplitViewController {
    /* instance variables */
    {TNSRef<NSSplitViewItem, void>="fRef"@"NSSplitViewItem"} _browserSplitViewItem;
    {TNSRef<NSView, void>="fRef"@"NSView"} _browserView;
    {TNSRef<FI_TBrowserViewController, void>="fRef"@"FI_TBrowserViewController"} _browserViewController;
    {TNSRef<NSSplitViewItem, void>="fRef"@"NSSplitViewItem"} _tagsSplitViewItem;
    {TNSRef<FI_TTagColumnTableViewController, void>="fRef"@"FI_TTagColumnTableViewController"} _tagColumnTableViewController;
    d _tagsColumnWidthCache;
}

@property (T@"NSSplitViewItem",R,D,N) tagsSplitViewItem;
@property (T@"FI_TSplitView",&,D) splitView;
@property (T@"FI_TUpdateLayerView",R,&,D,N) browserColumnView;
@property (T@"NSView",&,D,N) browserView;
@property (T@"FI_TBrowserViewController",&,N) browserViewController;
@property (T@"FI_TTagColumnTableViewController",&,N) tagColumnTableViewController;
@property (TB,R,D,N) isTagsColumnCollapsed;
@property (TB,R,D,N) isPreviewColumnCollapsed;

/* class methods */
+[FI_TBrowserSplitViewController keyPathsForValuesAffectingIsTagsColumnCollapsed];

/* instance methods */
-[FI_TBrowserSplitViewController initWithFrame:];
-[FI_TBrowserSplitViewController _viewControllerSupports10_10Features];
-[FI_TBrowserSplitViewController viewDidLoad];
-[FI_TBrowserSplitViewController aboutToTearDown];
-[FI_TBrowserSplitViewController splitView];
-[FI_TBrowserSplitViewController setSplitView:];
-[FI_TBrowserSplitViewController browserColumnView];
-[FI_TBrowserSplitViewController browserView];
-[FI_TBrowserSplitViewController setBrowserView:];
-[FI_TBrowserSplitViewController addBrowserViewToBrowserColumnView];
-[FI_TBrowserSplitViewController browserViewController];
-[FI_TBrowserSplitViewController setBrowserViewController:];
-[FI_TBrowserSplitViewController tagColumnTableViewController];
-[FI_TBrowserSplitViewController setTagColumnTableViewController:];
-[FI_TBrowserSplitViewController tagsSplitViewItem];
-[FI_TBrowserSplitViewController tagsColumnView];
-[FI_TBrowserSplitViewController isTagsColumnCollapsed];
-[FI_TBrowserSplitViewController expandTagsColumn:containerLayoutManager:];
-[FI_TBrowserSplitViewController collapseTagsColumn];
-[FI_TBrowserSplitViewController setTagsColumnCollapsed:delegate:containerLayoutManager:];
-[FI_TBrowserSplitViewController addTagsColumn:containerLayoutManager:];
-[FI_TBrowserSplitViewController removeTagsColumn];
-[FI_TBrowserSplitViewController setTagsColumnSelection:];
-[FI_TBrowserSplitViewController saveTagsColumnWidthToDisk:];
-[FI_TBrowserSplitViewController tagsColumnHasFocus];
-[FI_TBrowserSplitViewController splitViewDidResizeSubviews:];

@end

@interface FI_TBrowserTableColumnViewController : _NSBrowserTableColumnViewController {
    /* instance variables */
    {TNSRef<FI_TColumnViewController, void>="fRef"@"FI_TColumnViewController"} _columnViewController;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _btvWillMoveToSuperviewObserver;
}

/* instance methods */
-[FI_TBrowserTableColumnViewController loadView];
-[FI_TBrowserTableColumnViewController aboutToTearDown];
-[FI_TBrowserTableColumnViewController columnViewController];
-[FI_TBrowserTableColumnViewController selectionShouldChangeInTableView:];
-[FI_TBrowserTableColumnViewController browserTableView];
-[FI_TBrowserTableColumnViewController tableView:isGroupRow:];
-[FI_TBrowserTableColumnViewController tableView:selectionIndexesForProposedSelection:];

@end

@interface FI_TBrowserTableView : NSBrowserTableView <TShrinkToFitDelegateProtocol> {
    /* instance variables */
    {TFENodeOrderedSet="fNodeToIndexMap"{unordered_map<TFENode, unsigned long, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, unsigned long> > >="__table_"{__hash_table<std::__1::__hash_value_type<TFENode, unsigned long>, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, unsigned long>, std::__1::hash<TFENode>, true>, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, unsigned long>, std::__1::equal_to<TFENode>, true>, std::__1::allocator<std::__1::__hash_value_type<TFENode, unsigned long> > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, unsigned long>, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, unsigned long>, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, unsigned long>, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, unsigned long>, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, unsigned long>, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, unsigned long>, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, unsigned long>, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, unsigned long>, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, unsigned long>, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, unsigned long>, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, unsigned long>, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, unsigned long>, std::__1::hash<TFENode>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, unsigned long>, std::__1::equal_to<TFENode>, true> >="__value_"f}}}"fNodes"{TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}}} _nodeToRowSet;
    B _itemHitOnMouseDown;
    {TNSRef<FI_TTableViewShrinkToFitController, void>="fRef"@"FI_TTableViewShrinkToFitController"} _stfController;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _clipViewBoundsChangedObserver;
    q _disabledTrackingRow;
    {TNSRef<FI_TBrowserImmediateActionGestureRecognizerDelegate, void>="fRef"@"FI_TBrowserImmediateActionGestureRecognizerDelegate"} _immediateActionGestureRecognizerDelegate;
    {TNSRef<NSImmediateActionGestureRecognizer, void>="fRef"@"NSImmediateActionGestureRecognizer"} _quickLookImmediateActionGestureRecognizer;
    {TNSRef<NSImmediateActionGestureRecognizer, void>="fRef"@"NSImmediateActionGestureRecognizer"} _renameImmediateActionGestureRecognizer;
}

@property (T@"NSObject<TableView_Common_Delegate>",R,W) tvcDelegate;
@property (Tq,V_disabledTrackingRow) disabledTrackingRow;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TBrowserTableView initWithFrame:];
-[FI_TBrowserTableView _supportsTrackingAreasForCells];
-[FI_TBrowserTableView columnViewController];
-[FI_TBrowserTableView targetNode];
-[FI_TBrowserTableView dealloc];
-[FI_TBrowserTableView acceptsFirstResponder];
-[FI_TBrowserTableView tvcDelegate];
-[FI_TBrowserTableView becomeFirstResponder];
-[FI_TBrowserTableView acceptsFirstMouse:];
-[FI_TBrowserTableView shouldDelayWindowOrderingForEvent:];
-[FI_TBrowserTableView viewWillMoveToWindow:];
-[FI_TBrowserTableView viewDidMoveToWindow];
-[FI_TBrowserTableView viewWillMoveToSuperview:];
-[FI_TBrowserTableView viewDidMoveToSuperview];
-[FI_TBrowserTableView handleUnicodeTextInput:atTime:];
-[FI_TBrowserTableView disabledTrackingRow];
-[FI_TBrowserTableView setDisabledTrackingRow:];
-[FI_TBrowserTableView _trackDisabledClickWithEvent:];
-[FI_TBrowserTableView commonMouseDownAndEarlyReturn:];
-[FI_TBrowserTableView mouseDragged:];
-[FI_TBrowserTableView _typeSelectInterpretKeyEvent:];
-[FI_TBrowserTableView mouseDown:];
-[FI_TBrowserTableView hitTestForEvent:row:];
-[FI_TBrowserTableView _hitTestForEvent:atColumn:row:];
-[FI_TBrowserTableView quickLookWithEvent:];
-[FI_TBrowserTableView menuForEvent:];
-[FI_TBrowserTableView _wantsLiveResizeToUseCachedImage];
-[FI_TBrowserTableView scrollSelectedRowToVisible];
-[FI_TBrowserTableView selectRowIndexes:byExtendingSelection:];
-[FI_TBrowserTableView invalidateThumbnailForKeyNodes:];
-[FI_TBrowserTableView canDragRowsWithIndexes:atPoint:];
-[FI_TBrowserTableView reloadData];
-[FI_TBrowserTableView itemAtRow:];
-[FI_TBrowserTableView nodeAtRow:];
-[FI_TBrowserTableView rowForNode:];
-[FI_TBrowserTableView synchSelectionCache];
-[FI_TBrowserTableView selectedItems];
-[FI_TBrowserTableView insertSortedNodes:atIndexes:withAnimation:];
-[FI_TBrowserTableView removeNodes:atIndexes:withAnimation:];
-[FI_TBrowserTableView moveNode:atIndex:toIndex:];
-[FI_TBrowserTableView didRemoveRowView:forRow:];
-[FI_TBrowserTableView editColumn:row:withEvent:select:];
-[FI_TBrowserTableView renameSelectedItem];
-[FI_TBrowserTableView startEditingWithNode:renameOp:];
-[FI_TBrowserTableView stopEditing:];
-[FI_TBrowserTableView updateSTFEditorLocation];
-[FI_TBrowserTableView editingSelectionType];
-[FI_TBrowserTableView preparedCellAtColumn:row:];
-[FI_TBrowserTableView shrinkToFitTextViewAboutToOpen];
-[FI_TBrowserTableView shrinkToFitTextViewEditingComplete:];
-[FI_TBrowserTableView shrinkToFitTextViewAboutToClose];
-[FI_TBrowserTableView stfEditorController];
-[FI_TBrowserTableView rectOfRow:];
-[FI_TBrowserTableView frameOfCellAtColumn:row:];
-[FI_TBrowserTableView inputContext];
-[FI_TBrowserTableView keyDown:];
-[FI_TBrowserTableView updateDraggingItemsForDrag:];
-[FI_TBrowserTableView draggingEntered:];
-[FI_TBrowserTableView draggingExited:];
-[FI_TBrowserTableView draggingEnded:];
-[FI_TBrowserTableView _onlyAcceptRowDropOnContent];
-[FI_TBrowserTableView _setUpImmediateActionGestureRecognizers];

@end

@interface FI_TBrowserViewContainerController : FI_TViewController {
    /* instance variables */
    {TNSRef<NSViewController, void>="fRef"@"NSViewController"} _bannerViewController;
    {TNSRef<FI_TBrowserSplitViewController, void>="fRef"@"FI_TBrowserSplitViewController"} _browserSplitViewController;
    {TNSRef<FI_TSearchSliceController, void>="fRef"@"FI_TSearchSliceController"} _searchSliceController;
    {TNSRef<FI_TPathBarController, void>="fRef"@"FI_TPathBarController"} _pathBarController;
    {TNSRef<FI_TContainerLayoutManager, void>="fRef"@"FI_TContainerLayoutManager"} _containerLayoutManager;
    {TNSRef<NSMutableArray<NSLayoutConstraint *>, void>="fRef"@"NSMutableArray"} _layoutConstraints;
    {vector<TNotificationCenterObserver, std::__1::allocator<TNotificationCenterObserver> >="__begin_"^{TNotificationCenterObserver}"__end_"^{TNotificationCenterObserver}"__end_cap_"{__compressed_pair<TNotificationCenterObserver *, std::__1::allocator<TNotificationCenterObserver> >="__value_"^{TNotificationCenterObserver}}} _notificationCenterObservers;
}

@property (T@"FI_TContainerLayoutManager",&,D,N) containerLayoutManager;
@property (TB,R,D,N) bannerViewIsVisible;
@property (T@"FI_TBrowserSplitViewController",R,&,N) browserSplitViewController;
@property (T@"FI_TSearchSliceController",R,&,D,N) searchSliceController;
@property (T@"FI_TPathBarController",R,&,N) pathBarController;

/* instance methods */
-[FI_TBrowserViewContainerController initCommon];
-[FI_TBrowserViewContainerController initWithContentView:containerLayoutManager:];
-[FI_TBrowserViewContainerController viewLoaded];
-[FI_TBrowserViewContainerController aboutToTearDown];
-[FI_TBrowserViewContainerController tearDownAccessoryViews];
-[FI_TBrowserViewContainerController activateLayoutGuideRelatedConstraintsIfNeeded];
-[FI_TBrowserViewContainerController containerLayoutManager];
-[FI_TBrowserViewContainerController setContainerLayoutManager:];
-[FI_TBrowserViewContainerController browserSplitViewController];
-[FI_TBrowserViewContainerController browserSplitViewWrapper];
-[FI_TBrowserViewContainerController browserSplitView];
-[FI_TBrowserViewContainerController configureBrowserSplitViewWithBrowserViewController:];
-[FI_TBrowserViewContainerController bannerViewController];
-[FI_TBrowserViewContainerController bannerView];
-[FI_TBrowserViewContainerController bannerViewIsVisible];
-[FI_TBrowserViewContainerController newBannerViewWrapperWithBanner:];
-[FI_TBrowserViewContainerController configureBannerView:isInColumnView:isBackupBrowser:];
-[FI_TBrowserViewContainerController pathBarController];
-[FI_TBrowserViewContainerController pathBarView];
-[FI_TBrowserViewContainerController isPathBarVisible];
-[FI_TBrowserViewContainerController configurePathBar:browserContainerController:];
-[FI_TBrowserViewContainerController setPathBarTarget:selectedNodes:];
-[FI_TBrowserViewContainerController searchSliceController];
-[FI_TBrowserViewContainerController searchSliceView];
-[FI_TBrowserViewContainerController isSearchSliceViewVisible];
-[FI_TBrowserViewContainerController configureSearchSliceView:showSliceContainer:showSearchStringSlice:searchFilterUTIs:toolbarSearchField:browserContainerController:];

@end

@interface FI_TBrowserViewController : FI_TBaseBrowserViewController <FPUIActionViewControllerDelegate, TThumbnailExtractorDelegate, NSMenuDelegate, NSScrollViewDelegate> {
    /* instance variables */
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _resolvedTargetPath;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _unResolvedTargetPath;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _nodeBeingEdited;
    B _isShowingICloudDriveContent;
    B _iCloudMode;
    B _closingTarget;
    @"NSLayoutGuide" _contentInsetsLayoutGuide;
    {TNSRef<NSLayoutConstraint, void>="fRef"@"NSLayoutConstraint"} _minimumHeightConstraint;
    {TNSRef<NSMutableArray<NSLayoutConstraint *>, void>="fRef"@"NSMutableArray"} _layoutConstraints;
    {vector<TKeyValueBinder, std::__1::allocator<TKeyValueBinder> >="__begin_"^{TKeyValueBinder}"__end_"^{TKeyValueBinder}"__end_cap_"{__compressed_pair<TKeyValueBinder *, std::__1::allocator<TKeyValueBinder> >="__value_"^{TKeyValueBinder}}} _viewSettingsBinders;
    @"NSView" _browserView;
    {unordered_map<TFENode, ContainerObservingOptions, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, ContainerObservingOptions> > >="__table_"{__hash_table<std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, std::__1::hash<TFENode>, true>, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, std::__1::equal_to<TFENode>, true>, std::__1::allocator<std::__1::__hash_value_type<TFENode, ContainerObservingOptions> > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, std::__1::hash<TFENode>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, ContainerObservingOptions>, std::__1::equal_to<TFENode>, true> >="__value_"f}}} _openContainerMap;
    {CGPoint="x"d"y"d} _savedScrollPosition;
    i _sortBy;
    {TNSRef<FI_TBrowserViewDataSource, void>="fRef"@"FI_TBrowserViewDataSource"} _dataSource;
    {TNSRef<FI_TContainerLayoutManager, void>="fRef"@"FI_TContainerLayoutManager"} _containerLayoutManager;
    B _shouldSuspendPendingSelectionsAndRenamesDuringAnimation;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _pendingNodesToSelect;
    B _shouldEditPendingNodesToSelect;
    {TNSRef<FI_TRenameOperation, void>="fRef"@"FI_TRenameOperation"} _editPendingNodesToSelectRenameOp;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _nodesBeingDragged;
    B _isInitialConfigInProgress;
    B _grouping;
    B _userHasInteractedWithView;
    B _forceScrollToTop;
    d _scrollDistanceFromTop;
    B _shouldRestoreScrollDistance;
    B _unbindingViewSettings;
    B _allowAppCentricLibraryIcons;
    B _selectionHasBeenHandled;
    B _delayNextPreviewPaneRetarget;
    d _lastArrowKeyDownTimeSince1970;
    {shared_ptr<TThumbnailExtractorController>="__ptr_"^{TThumbnailExtractorController}"__cntrl_"^{__shared_weak_count}} _thumbnailController;
    {vector<std::__1::shared_ptr<TIconFetcher>, std::__1::allocator<std::__1::shared_ptr<TIconFetcher> > >="__begin_"^{shared_ptr<TIconFetcher>}"__end_"^{shared_ptr<TIconFetcher>}"__end_cap_"{__compressed_pair<std::__1::shared_ptr<TIconFetcher> *, std::__1::allocator<std::__1::shared_ptr<TIconFetcher> > >="__value_"^{shared_ptr<TIconFetcher>}}} _pendingIconFetchers;
    {TNSRef<FI_TICloudNoDocumentsViewController, void>="fRef"@"FI_TICloudNoDocumentsViewController"} _iCloudNoDocumentsViewController;
    {TNSRef<FI_TLoadingViewController, void>="fRef"@"FI_TLoadingViewController"} _loadingViewController;
    {TNSRef<NSViewController, void>="fRef"@"NSViewController"} _authenticationViewController;
    @"NSVisualEffectView" _authenticationBackgroundView;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _viewSettingsObserver;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _sortByBinder;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _contentInsetsDidChangeObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _dataSourceChangedObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _scrollViewWillLiveScrollObserver;
    {vector<TNotificationCenterObserver, std::__1::allocator<TNotificationCenterObserver> >="__begin_"^{TNotificationCenterObserver}"__end_"^{TNotificationCenterObserver}"__end_cap_"{__compressed_pair<TNotificationCenterObserver *, std::__1::allocator<TNotificationCenterObserver> >="__value_"^{TNotificationCenterObserver}}} _notificationObservers;
}

@property (TB,GisInitialConfigInProgress,V_isInitialConfigInProgress) initialConfigInProgress;
@property (T@"FI_TContainerLayoutManager",&,D,N) containerLayoutManager;
@property (T@"FI_TBrowserViewDataSource",&,N) dataSource;
@property (TQ,R,D,N) itemCount;
@property (T^{TThumbnailExtractorController={TThumbnailExtractor={mutex={_opaque_pthread_mutex_t=q[56c]}}{shared_ptr<TThumbnailExtractorThread>=^{TThumbnailExtractorThread}^{__shared_weak_count}}iI{duration<long long, std::__1::ratio<1, 1000> >=q}B{function<bool (const TFENode &, unsigned int)>={type=[32C]}^{__base<bool (const TFENode &, unsigned int)>}}{function<void (const std::__1::vector<TThumbnailExtractorData, std::__1::allocator<TThumbnailExtractorData> > &)>={type=[32C]}^{__base<void (const std::__1::vector<TThumbnailExtractorData, std::__1::allocator<TThumbnailExtractorData> > &)>}}}{TNSWeakPtr<NSObject<TThumbnailExtractorDelegate>, void>={TNSRef<NSValue, void>=@}}},R,D,N) thumbnailController;
@property (TB,N,V_selectionHasBeenHandled) selectionHasBeenHandled;
@property (TB,R,N) isSnapshotImageBrowser;
@property (TB,R,N) isBackupBrowser;
@property (T{CGPoint=dd},N,V_savedScrollPosition) scrollPosition;
@property (T@"NSView",W,N,V_browserView) browserView;
@property (TB,N,GisGrouping,V_grouping) grouping;
@property (Ti,N) sortBy;
@property (TB,N,V_userHasInteractedWithView) userHasInteractedWithView;
@property (TB,N,V_forceScrollToTop) forceScrollToTop;
@property (Td,N,V_scrollDistanceFromTop) scrollDistanceFromTop;
@property (TB,V_shouldRestoreScrollDistance) shouldRestoreScrollDistance;
@property (TB,V_delayNextPreviewPaneRetarget) delayNextPreviewPaneRetarget;
@property (TB,R,V_allowAppCentricLibraryIcons) allowAppCentricLibraryIcons;
@property (TB,R,V_iCloudMode) iCloudMode;
@property (TB,R,V_unbindingViewSettings) unbindingViewSettings;
@property (TB,R,V_closingTarget) closingTarget;
@property (TB,R,N) downloadsUbiquitousContents;
@property (Tr^{TFENode=^{OpaqueNodeRef}},R) snapshotNode;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;
@property (Tc,S_setWantsPageAlignedHorizontalAxis:) _wantsPageAlignedHorizontalAxis;
@property (Tc,S_setWantsPageAlignedVerticalAxis:) _wantsPageAlignedVerticalAxis;

/* instance methods */
-[FI_TBrowserViewController computeTargetPathsFor:];
-[FI_TBrowserViewController retargetedInternally:];
-[FI_TBrowserViewController saveTransientViewState];
-[FI_TBrowserViewController restoreTransientViewState];
-[FI_TBrowserViewController initCommon];
-[FI_TBrowserViewController initWithTargetPath:containerLayoutManager:containerController:];
-[FI_TBrowserViewController dealloc];
-[FI_TBrowserViewController viewLoaded];
-[FI_TBrowserViewController aboutToTearDown];
-[FI_TBrowserViewController aboutToDestroyBrowserView];
-[FI_TBrowserViewController nibName];
-[FI_TBrowserViewController browserViewState];
-[FI_TBrowserViewController restoreBrowserViewState:];
-[FI_TBrowserViewController searchString];
-[FI_TBrowserViewController showHiddenFilesPreferenceChanged];
-[FI_TBrowserViewController browserViewEffectiveAppearanceChanged];
-[FI_TBrowserViewController setContainerController:];
-[FI_TBrowserViewController containerLayoutManager];
-[FI_TBrowserViewController setContainerLayoutManager:];
-[FI_TBrowserViewController dataSource];
-[FI_TBrowserViewController setDataSource:];
-[FI_TBrowserViewController baseView];
-[FI_TBrowserViewController downloadsUbiquitousContents];
-[FI_TBrowserViewController makeBrowserViewFirstResponder];
-[FI_TBrowserViewController browserView];
-[FI_TBrowserViewController viewStyle];
-[FI_TBrowserViewController sortBy];
-[FI_TBrowserViewController setSortBy:];
-[FI_TBrowserViewController setIconSize:];
-[FI_TBrowserViewController resetICloudMode:];
-[FI_TBrowserViewController shouldOpenDSStoreForContainer:];
-[FI_TBrowserViewController activateLayoutGuideRelatedConstraintsIfNeeded];
-[FI_TBrowserViewController updateLayoutGuideRelatedConstraintsIfNeeded];
-[FI_TBrowserViewController didScrollInScrollView:];
-[FI_TBrowserViewController target];
-[FI_TBrowserViewController browserRoot];
-[FI_TBrowserViewController targetPath];
-[FI_TBrowserViewController resolvedTargetPath];
-[FI_TBrowserViewController settingsNode];
-[FI_TBrowserViewController trimPath:forNode:];
-[FI_TBrowserViewController isSnapshotImageBrowser];
-[FI_TBrowserViewController isBackupBrowser];
-[FI_TBrowserViewController isTimeMachineBrowser];
-[FI_TBrowserViewController syncOnActivateIfRemoteTarget];
-[FI_TBrowserViewController windowDidBecomeMain:];
-[FI_TBrowserViewController browserViewDidMoveToWindow];
-[FI_TBrowserViewController selectionChanged];
-[FI_TBrowserViewController getSelectedNodes:forContainer:upTo:];
-[FI_TBrowserViewController suspendPendingNodeSelectionDuringAnimation];
-[FI_TBrowserViewController _selectNodesNowOrLaterDetails:startEditing:renameOp:];
-[FI_TBrowserViewController selectNodesNowOrLater:];
-[FI_TBrowserViewController _superSelectNodesForTask:startEditing:];
-[FI_TBrowserViewController selectNodesForTask:startEditing:];
-[FI_TBrowserViewController attemptToSelectPendingNodes];
-[FI_TBrowserViewController setPendingNodesToSelect:startEditing:renameOp:];
-[FI_TBrowserViewController clearPendingNodesToSelect];
-[FI_TBrowserViewController hasPendingNodesToSelect];
-[FI_TBrowserViewController pendingNodesToSelectUpTo:];
-[FI_TBrowserViewController setSelectionChangedAnimationsEnabled:];
-[FI_TBrowserViewController getVisibleNodes:];
-[FI_TBrowserViewController nodeIsSelected:];
-[FI_TBrowserViewController ubiquityStatusChange:];
-[FI_TBrowserViewController typeSelectCandidateNodes];
-[FI_TBrowserViewController shouldTypeSelectForEvent:withCurrentSearchString:];
-[FI_TBrowserViewController selectionChangedByUserAction:];
-[FI_TBrowserViewController nodesBeingDragged];
-[FI_TBrowserViewController setNodesBeingDragged:];
-[FI_TBrowserViewController draggingSession:endedAtPoint:operation:];
-[FI_TBrowserViewController receivingDrag];
-[FI_TBrowserViewController inBrowseMode];
-[FI_TBrowserViewController sidebarDidChangeVisibility:];
-[FI_TBrowserViewController commonPostMouseDown:];
-[FI_TBrowserViewController updateSubviewContentInsets:];
-[FI_TBrowserViewController refreshSubviewContentInsets];
-[FI_TBrowserViewController updateScrollPosition];
-[FI_TBrowserViewController currentScrollPosition];
-[FI_TBrowserViewController saveScrollPosition];
-[FI_TBrowserViewController shouldSaveAndRestoreScrollDistanceFromTop];
-[FI_TBrowserViewController minimumViewSize];
-[FI_TBrowserViewController idealContentSize];
-[FI_TBrowserViewController shouldCalculateFolderSizesForContainer:];
-[FI_TBrowserViewController shouldObserveSpotlightAttributesForContainer:];
-[FI_TBrowserViewController nodeObserverOptionsForContainer:];
-[FI_TBrowserViewController showEjectButtonForNode:];
-[FI_TBrowserViewController nodeIsDimmed:];
-[FI_TBrowserViewController nodeIsGroupNode:];
-[FI_TBrowserViewController groupingByTag];
-[FI_TBrowserViewController groupNodeOfNode:];
-[FI_TBrowserViewController canBrowseNode:];
-[FI_TBrowserViewController allowsBrowsingPackages];
-[FI_TBrowserViewController panelDisableNode:];
-[FI_TBrowserViewController prefetchEnableStates:];
-[FI_TBrowserViewController canSelectNode:];
-[FI_TBrowserViewController allowsMultipleSelection];
-[FI_TBrowserViewController canClickDimmedNodes];
-[FI_TBrowserViewController clickedOnDisabledNode:];
-[FI_TBrowserViewController nodesWithViews];
-[FI_TBrowserViewController nodeBeingEdited];
-[FI_TBrowserViewController setNodeBeingEdited:];
-[FI_TBrowserViewController editingSelectionType];
-[FI_TBrowserViewController nodesToRestore];
-[FI_TBrowserViewController pendingIconFetchers];
-[FI_TBrowserViewController addPendingIconFetcher:];
-[FI_TBrowserViewController removePendingIconFetcher:];
-[FI_TBrowserViewController fetchIconifiedThumbnails];
-[FI_TBrowserViewController thumbnailTypeToPrefetch];
-[FI_TBrowserViewController thumbnailController];
-[FI_TBrowserViewController waitingForThumbnailForNode:];
-[FI_TBrowserViewController getThumbnailExtractorData:forNode:];
-[FI_TBrowserViewController invalidateThumbnailForKeyNodes:];
-[FI_TBrowserViewController updateQueryHitPreviewForNode:];
-[FI_TBrowserViewController thumbnailTargetNodeForNode:];
-[FI_TBrowserViewController includeBadgeInIconImage];
-[FI_TBrowserViewController iconImageForNode:];
-[FI_TBrowserViewController openPreviewPanelInFullScreen:];
-[FI_TBrowserViewController shouldDelayNextPreviewPaneRetargetForCurrentKey:];
-[FI_TBrowserViewController previewPaneDisplayDelay];
-[FI_TBrowserViewController shouldDelayNextPreviewPaneRetargetForKeyDownEvent:currentKey:];
-[FI_TBrowserViewController dataSourceChanged:];
-[FI_TBrowserViewController viewDidSyncToDataSource:];
-[FI_TBrowserViewController viewDidFullyPopulate];
-[FI_TBrowserViewController nodeAtIndex:];
-[FI_TBrowserViewController indexForNode:];
-[FI_TBrowserViewController containsNode:];
-[FI_TBrowserViewController getNodes:fromArray:upTo:];
-[FI_TBrowserViewController getNodes:fromIndexSet:upTo:];
-[FI_TBrowserViewController flushNodeEventsWithCompletion:];
-[FI_TBrowserViewController delayNodeEventHandling:];
-[FI_TBrowserViewController cancelDelayedNodeEventHandling];
-[FI_TBrowserViewController syncAllContainers];
-[FI_TBrowserViewController showAllExtensionsPrefChanged];
-[FI_TBrowserViewController sortFoldersFirstPrefChanged];
-[FI_TBrowserViewController mayResortChildrenAfterNameChange];
-[FI_TBrowserViewController openTarget];
-[FI_TBrowserViewController closeTarget];
-[FI_TBrowserViewController openContainer:];
-[FI_TBrowserViewController openContainers:];
-[FI_TBrowserViewController closeContainer:];
-[FI_TBrowserViewController closeContainers:];
-[FI_TBrowserViewController openedContainers];
-[FI_TBrowserViewController isContainerOpen:];
-[FI_TBrowserViewController isKnownContainer:];
-[FI_TBrowserViewController adjustObserverOptions];
-[FI_TBrowserViewController reusingDataSource];
-[FI_TBrowserViewController resortDataSource:];
-[FI_TBrowserViewController resortDataSource:withSortBy:completionHandler:];
-[FI_TBrowserViewController shouldSortInIncreasingOrderForSortBy:];
-[FI_TBrowserViewController shouldSortFoldersFirstForSortBy:groupBy:];
-[FI_TBrowserViewController groupBy];
-[FI_TBrowserViewController snapshotNode];
-[FI_TBrowserViewController validateShare:];
-[FI_TBrowserViewController privateBindSettings];
-[FI_TBrowserViewController bindViewSettings];
-[FI_TBrowserViewController unbindViewSettings];
-[FI_TBrowserViewController refreshNodeSettings:];
-[FI_TBrowserViewController isShowingICloudDriveContent];
-[FI_TBrowserViewController showingNoDocumentsUI];
-[FI_TBrowserViewController refreshNoDocumentsView];
-[FI_TBrowserViewController shouldShowNoDocumentsUI];
-[FI_TBrowserViewController configureForNoDocuments:];
-[FI_TBrowserViewController shouldShowAuthenticationUI];
-[FI_TBrowserViewController viewToCoverWithAuthenticationUI];
-[FI_TBrowserViewController configureForAuthenticationUI:];
-[FI_TBrowserViewController actionControllerDidFinishAction:error:];
-[FI_TBrowserViewController configureForAuthenticationUI];
-[FI_TBrowserViewController viewToOverlayForLoadingUI];
-[FI_TBrowserViewController itemCountForLoadingUI];
-[FI_TBrowserViewController configureForLoadingUI:];
-[FI_TBrowserViewController showingLoadingUI];
-[FI_TBrowserViewController canDoubleClick:];
-[FI_TBrowserViewController openSelectionWithModifiers:allowTabs:];
-[FI_TBrowserViewController validateSelectAll:];
-[FI_TBrowserViewController validateDeselectAll:];
-[FI_TBrowserViewController validateSortBy:];
-[FI_TBrowserViewController validateDuplicate:];
-[FI_TBrowserViewController validateRename:];
-[FI_TBrowserViewController validateMoveToTrash:];
-[FI_TBrowserViewController validateRemoveTag:];
-[FI_TBrowserViewController cmdRemoveTag:];
-[FI_TBrowserViewController validateEditTags:];
-[FI_TBrowserViewController cmdEditTags:];
-[FI_TBrowserViewController editTagsForNodes:withPopoverBelowView:verticalInset:];
-[FI_TBrowserViewController handleKeyDown:currentKey:];
-[FI_TBrowserViewController swipeWithEvent:];
-[FI_TBrowserViewController handleMagnify:];
-[FI_TBrowserViewController startEditingNodeNowOrLater:renameOp:];
-[FI_TBrowserViewController zoomImageForNode:contentRect:];
-[FI_TBrowserViewController quickLookHandleEvent:];
-[FI_TBrowserViewController openQuickLookNode:];
-[FI_TBrowserViewController quickLookShouldShowOpenButtonForNode:];
-[FI_TBrowserViewController beginDraggingNodes:mouseDownEvent:dragSourceView:];
-[FI_TBrowserViewController dragFlockLabelImageForNode:outFrame:inView:];
-[FI_TBrowserViewController dragFlockIconImageForNode:atIconSize:inView:];
-[FI_TBrowserViewController dragFlockingImageComponentsForNode:dropTargetView:];
-[FI_TBrowserViewController performDrop];
-[FI_TBrowserViewController canAllNodesBeOpened:];
-[FI_TBrowserViewController registerContainerWithNodeKeyCache:];
-[FI_TBrowserViewController unregisterContainerWithNodeKeyCache:];
-[FI_TBrowserViewController isInitialConfigInProgress];
-[FI_TBrowserViewController setInitialConfigInProgress:];
-[FI_TBrowserViewController delayNextPreviewPaneRetarget];
-[FI_TBrowserViewController setDelayNextPreviewPaneRetarget:];
-[FI_TBrowserViewController selectionHasBeenHandled];
-[FI_TBrowserViewController setSelectionHasBeenHandled:];
-[FI_TBrowserViewController scrollPosition];
-[FI_TBrowserViewController setScrollPosition:];
-[FI_TBrowserViewController setBrowserView:];
-[FI_TBrowserViewController isGrouping];
-[FI_TBrowserViewController setGrouping:];
-[FI_TBrowserViewController userHasInteractedWithView];
-[FI_TBrowserViewController setUserHasInteractedWithView:];
-[FI_TBrowserViewController forceScrollToTop];
-[FI_TBrowserViewController setForceScrollToTop:];
-[FI_TBrowserViewController scrollDistanceFromTop];
-[FI_TBrowserViewController setScrollDistanceFromTop:];
-[FI_TBrowserViewController shouldRestoreScrollDistance];
-[FI_TBrowserViewController setShouldRestoreScrollDistance:];
-[FI_TBrowserViewController allowAppCentricLibraryIcons];
-[FI_TBrowserViewController iCloudMode];
-[FI_TBrowserViewController unbindingViewSettings];
-[FI_TBrowserViewController closingTarget];

@end

@interface FI_TBrowserViewDataSource : NSObject <TReadWriteLockingProtocol, TCoalescingNodeObserverProtocol> {
    /* instance variables */
    {TReadWriteLock="fRWLock"{_opaque_pthread_rwlock_t="__sig"q"__opaque"[192c]}} _lock;
    {TRef<NSObject<OS_dispatch_queue> *, TRetainReleasePolicy<dispatch_queue_t> >="fRef"@"NSObject<OS_dispatch_queue>"} _workerSerialQueue;
    {unique_ptr<TBlockingQueue, std::__1::default_delete<TBlockingQueue> >="__ptr_"{__compressed_pair<TBlockingQueue *, std::__1::default_delete<TBlockingQueue> >="__value_"^{TBlockingQueue}}} _callBackQueue;
    B _isTornDown;
    {TNSRef<FI_TBVDSBulkConfigChangedState, void>="fRef"@"FI_TBVDSBulkConfigChangedState"} _bulkConfigChangedState;
    {unordered_map<TFENode, TChildrenData, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TChildrenData> > >="__table_"{__hash_table<std::__1::__hash_value_type<TFENode, TChildrenData>, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, TChildrenData>, std::__1::hash<TFENode>, true>, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, TChildrenData>, std::__1::equal_to<TFENode>, true>, std::__1::allocator<std::__1::__hash_value_type<TFENode, TChildrenData> > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TChildrenData>, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TChildrenData>, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TChildrenData>, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TChildrenData>, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TChildrenData>, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TChildrenData>, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TChildrenData>, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TChildrenData>, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TChildrenData>, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TChildrenData>, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TChildrenData>, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, TChildrenData>, std::__1::hash<TFENode>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, TChildrenData>, std::__1::equal_to<TFENode>, true> >="__value_"f}}} _nodeToChildrenDataMap;
    B _checkChildrenForTags;
    i _sortBy;
    B _isSortInIncreasingOrder;
    B _isSortFoldersFirst;
    {unordered_map<TFENode, TGroupModeData, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TGroupModeData> > >="__table_"{__hash_table<std::__1::__hash_value_type<TFENode, TGroupModeData>, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, TGroupModeData>, std::__1::hash<TFENode>, true>, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, TGroupModeData>, std::__1::equal_to<TFENode>, true>, std::__1::allocator<std::__1::__hash_value_type<TFENode, TGroupModeData> > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TGroupModeData>, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TGroupModeData>, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TGroupModeData>, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TGroupModeData>, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TGroupModeData>, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TGroupModeData>, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TGroupModeData>, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TGroupModeData>, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TGroupModeData>, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TGroupModeData>, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TGroupModeData>, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, TGroupModeData>, std::__1::hash<TFENode>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, TGroupModeData>, std::__1::equal_to<TFENode>, true> >="__value_"f}}} _containerNodeToGroupDataMap;
    i _groupBy;
    {unordered_map<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void>, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> > > >="__table_"{__hash_table<std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, std::__1::hash<TFENode>, true>, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, std::__1::equal_to<TFENode>, true>, std::__1::allocator<std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> > > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, std::__1::hash<TFENode>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, TNSRef<FI_TBVDSBusyStateIncrementer, void> >, std::__1::equal_to<TFENode>, true> >="__value_"f}}} _firstPopBusyStateIncrementers;
    {atomic<unsigned long>="__a_"{__cxx_atomic_impl<unsigned long, std::__1::__cxx_atomic_base_impl<unsigned long> >="__a_value"AQ}} _busyStateRefCount;
    {shared_ptr<TCoalescingNodeObserverCocoaBridge>="__ptr_"^{TCoalescingNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _nodeObserver;
    {unordered_set<TFENode, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<TFENode> >="__table_"{__hash_table<TFENode, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<TFENode> >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<TFENode, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *>, std::__1::allocator<std::__1::__hash_node<TFENode, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<TFENode, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<TFENode, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::hash<TFENode> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::equal_to<TFENode> >="__value_"f}}} _alwaysVisibleNodes;
    B _isSwitchingViewStyles;
    {unordered_map<TFENode, TOpenContainerOptions, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TOpenContainerOptions> > >="__table_"{__hash_table<std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, std::__1::hash<TFENode>, true>, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, std::__1::equal_to<TFENode>, true>, std::__1::allocator<std::__1::__hash_value_type<TFENode, TOpenContainerOptions> > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, std::__1::hash<TFENode>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, TOpenContainerOptions>, std::__1::equal_to<TFENode>, true> >="__value_"f}}} _pendingNodeToOpenContainerOptions;
    {unordered_map<TFENode, NodeNotificationOptions, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, NodeNotificationOptions> > >="__table_"{__hash_table<std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, std::__1::hash<TFENode>, true>, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, std::__1::equal_to<TFENode>, true>, std::__1::allocator<std::__1::__hash_value_type<TFENode, NodeNotificationOptions> > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, std::__1::hash<TFENode>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, NodeNotificationOptions>, std::__1::equal_to<TFENode>, true> >="__value_"f}}} _pendingNodeToCloseContainerOptions;
}

@property (Ti,R,D) sortBy;
@property (TB,R,D) isSortInIncreasingOrder;
@property (TB,R,D) isSortFoldersFirst;
@property (Ti,D) groupBy;
@property (TB,D) checkChildrenForTags;
@property (TB,R,D) isBusy;
@property (TB,D) bulkConfigInProgress;
@property (TB,D,GisSwitchingViewStyles) switchingViewStyles;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TBrowserViewDataSource init];
-[FI_TBrowserViewDataSource initWithSortBy:sortInIncreasingOrder:sortFoldersFirst:groupBy:checkChildrenForTags:];
-[FI_TBrowserViewDataSource dealloc];
-[FI_TBrowserViewDataSource aboutToTearDown];
-[FI_TBrowserViewDataSource callOnMainThread:];
-[FI_TBrowserViewDataSource handlePendingCallBacks:];
-[FI_TBrowserViewDataSource openContainerNodes:];
-[FI_TBrowserViewDataSource _openContainerNodesOnWorkerQueue:busyStateIncrementer:isSwitchingViewStyles:];
-[FI_TBrowserViewDataSource closeContainerNodes:];
-[FI_TBrowserViewDataSource _closeContainerNodesOnWorkerQueue:busyStateIncrementer:isSwitchingViewStyles:];
-[FI_TBrowserViewDataSource adjustContainerNodeObserverOptions:];
-[FI_TBrowserViewDataSource alwaysVisibleNodes];
-[FI_TBrowserViewDataSource setAlwaysVisibleNodes:];
-[FI_TBrowserViewDataSource bulkConfigInProgress];
-[FI_TBrowserViewDataSource setBulkConfigInProgress:];
-[FI_TBrowserViewDataSource _addFirstBVDSBusyStateIncrementerForNode:];
-[FI_TBrowserViewDataSource _removeFirstBVDSBusyStateIncrementerForNode:];
-[FI_TBrowserViewDataSource _removeFirstBVDSBusyStateIncrementerForNodeWhileLocked:];
-[FI_TBrowserViewDataSource _removeAllFirstBVDSBusyStateIncrementers];
-[FI_TBrowserViewDataSource _removeAllFirstBVDSBusyStateIncrementersWhileLocked];
-[FI_TBrowserViewDataSource containerNodeIsPopulated:];
-[FI_TBrowserViewDataSource isBusy];
-[FI_TBrowserViewDataSource _incrementBusyStateRefCount];
-[FI_TBrowserViewDataSource _decrementBusyStateRefCount];
-[FI_TBrowserViewDataSource isSwitchingViewStyles];
-[FI_TBrowserViewDataSource setSwitchingViewStyles:];
-[FI_TBrowserViewDataSource checkChildrenForTags];
-[FI_TBrowserViewDataSource setCheckChildrenForTags:];
-[FI_TBrowserViewDataSource _recheckChildrenForTagsOnWorkerQueue:];
-[FI_TBrowserViewDataSource atLeastOneTaggedChildInContainerNode:];
-[FI_TBrowserViewDataSource sortedChildrenForContainerNode:];
-[FI_TBrowserViewDataSource numberOfSortedChildrenForContainerNode:];
-[FI_TBrowserViewDataSource childOfContainerNode:atIndex:];
-[FI_TBrowserViewDataSource indexForChild:forContainerNode:];
-[FI_TBrowserViewDataSource isNode:childOfContainerNode:];
-[FI_TBrowserViewDataSource isContainerNode:];
-[FI_TBrowserViewDataSource isSortInIncreasingOrder];
-[FI_TBrowserViewDataSource isSortFoldersFirst];
-[FI_TBrowserViewDataSource sortBy];
-[FI_TBrowserViewDataSource setSortBy:inIncreasingOrder:sortFoldersFirst:completionHandler:];
-[FI_TBrowserViewDataSource _resortOnWorkerQueue:completionHandler:forceResort:];
-[FI_TBrowserViewDataSource _newGroupComparatorForContainerNode:withGroupManager:];
-[FI_TBrowserViewDataSource _newSortComparatorForContainerNode:calculateFolderSizes:];
-[FI_TBrowserViewDataSource isInGroupMode];
-[FI_TBrowserViewDataSource groupBy];
-[FI_TBrowserViewDataSource setGroupBy:];
-[FI_TBrowserViewDataSource _rebuildOnWorkerQueue:];
-[FI_TBrowserViewDataSource sortedGroupNodesForContainerNode:];
-[FI_TBrowserViewDataSource numberOfGroupNodesForContainerNode:];
-[FI_TBrowserViewDataSource indexForGroupNode:forContainerNode:];
-[FI_TBrowserViewDataSource groupNodeOfContainerNode:atIndex:];
-[FI_TBrowserViewDataSource getGroupedChildren:forContainerNode:countGroups:];
-[FI_TBrowserViewDataSource numberOfGroupedChildrenForContainerNode:countGroups:];
-[FI_TBrowserViewDataSource groupedChildOfContainerNode:atIndex:countGroups:];
-[FI_TBrowserViewDataSource indexForGroupedChild:forContainerNode:countGroups:];
-[FI_TBrowserViewDataSource isNode:groupedChildOfContainerNode:];
-[FI_TBrowserViewDataSource _isContainerNode:];
-[FI_TBrowserViewDataSource _isGroupNode:];
-[FI_TBrowserViewDataSource isGroupNode:inContainerNode:];
-[FI_TBrowserViewDataSource _groupManagerForNode:calculateFolderSizes:];
-[FI_TBrowserViewDataSource typeSelectCandidates];
-[FI_TBrowserViewDataSource flushPendingEvents:];
-[FI_TBrowserViewDataSource delayNodeEventHandling:];
-[FI_TBrowserViewDataSource cancelDelayedNodeEventHandling];
-[FI_TBrowserViewDataSource coalescingNodeObserver:nodesAdded:toObservedNode:];
-[FI_TBrowserViewDataSource coalescingNodeObserver:nodesChanged:inObservedNode:];
-[FI_TBrowserViewDataSource coalescingNodeObserver:spotlightAttrSyncCompleted:];
-[FI_TBrowserViewDataSource coalescingNodeObserver:nodesDeleted:fromObservedNode:];
-[FI_TBrowserViewDataSource coalescingNodeObserver:groupDefinitionChanged:];
-[FI_TBrowserViewDataSource handleOpenSyncCompletedAndChildListUpdated:containerNodeSet:nodeToChildrenDataMapToModify:groupModeDataToModify:dataSourceChangedListToModify:isInGroupMode:checkChildrenForTags:];
-[FI_TBrowserViewDataSource coalescingNodeObserver:openSyncStarted:];
-[FI_TBrowserViewDataSource coalescingNodeObserver:openSyncCompleted:];
-[FI_TBrowserViewDataSource coalescingNodeObserver:openChildListUpdated:];
-[FI_TBrowserViewDataSource _modifyChildrenOfContainerAsync:withUnlockedFunctor:];
-[FI_TBrowserViewDataSource lockForRead];
-[FI_TBrowserViewDataSource unlockForRead];
-[FI_TBrowserViewDataSource lockForWrite];
-[FI_TBrowserViewDataSource unlockForWrite];

@end

@interface FI_TBrowserViewSwitchAnimator : NSObject {
    /* instance variables */
    {TNSRef<NSWindow, void>="fRef"@"NSWindow"} _parentWindow;
    {TNSRef<NSWindow, void>="fRef"@"NSWindow"} _coverWindow;
    {TRef<CGImage *, TRetainReleasePolicy<CGImageRef> >="fRef"^{CGImage}} _initialBrowserImage;
    {TNSRef<CALayer, void>="fRef"@"CALayer"} _initialBrowserLayer;
    {TRef<CGImage *, TRetainReleasePolicy<CGImageRef> >="fRef"^{CGImage}} _finalBrowserImage;
    {TNSRef<CALayer, void>="fRef"@"CALayer"} _finalBrowserLayer;
}

/* instance methods */
-[FI_TBrowserViewSwitchAnimator aboutToTearDown];
-[FI_TBrowserViewSwitchAnimator dealloc];
-[FI_TBrowserViewSwitchAnimator setParentWindow:];
-[FI_TBrowserViewSwitchAnimator setInitialBrowserImage:];
-[FI_TBrowserViewSwitchAnimator setFinalBrowserImage:];
-[FI_TBrowserViewSwitchAnimator initialBrowserLayer];
-[FI_TBrowserViewSwitchAnimator finalBrowserLayer];
-[FI_TBrowserViewSwitchAnimator createCoverWindowWithFrame:];
-[FI_TBrowserViewSwitchAnimator hideCoverWindow];
-[FI_TBrowserViewSwitchAnimator showCoverWindowWithFrame:];
-[FI_TBrowserViewSwitchAnimator animateTransition];

@end

@interface FI_TButton : NSButton {
    /* instance variables */
    {TNSRef<NSColor, void>="fRef"@"NSColor"} _titleColor;
    {TNSRef<NSColor, void>="fRef"@"NSColor"} _alternateTitleColor;
    {CGSize="width"d"height"d} _maxSize;
    {CGSize="width"d"height"d} _minSize;
    c _acceptsFirstMouse;
    {TriStateBool="fState"i} _isEnabledCacheWhenNotKey;
    B _isInsideWindowChangedKeyState;
    {TNSRef<FI_TTargetActionFunctor, void>="fRef"@"FI_TTargetActionFunctor"} _glue;
    {unique_ptr<FI_TBestFitStringSelector, std::__1::default_delete<FI_TBestFitStringSelector> >="__ptr_"{__compressed_pair<FI_TBestFitStringSelector *, std::__1::default_delete<FI_TBestFitStringSelector> >="__value_"^{FI_TBestFitStringSelector}}} _bestFitTitleSelector;
    {unique_ptr<FI_TBestFitStringSelector, std::__1::default_delete<FI_TBestFitStringSelector> >="__ptr_"{__compressed_pair<FI_TBestFitStringSelector *, std::__1::default_delete<FI_TBestFitStringSelector> >="__value_"^{FI_TBestFitStringSelector}}} _bestFitAlternateTitleSelector;
}

@property (T@"NSColor",&,N) titleColor;
@property (T@"NSColor",&,N) alternateTitleColor;
@property (T{CGSize=dd},N,V_maxSize) maxSize;
@property (T{CGSize=dd},N,V_minSize) minSize;
@property (Tc,D) acceptsFirstMouse;

/* class methods */
+[FI_TButton cellClass];

/* instance methods */
-[FI_TButton initWithFrame:];
-[FI_TButton initWithCoder:];
-[FI_TButton awakeFromNib];
-[FI_TButton initCommon];
-[FI_TButton awakeCommon];
-[FI_TButton setButtonAction:];
-[FI_TButton updateTitleColor];
-[FI_TButton titleColor];
-[FI_TButton setTitleColor:];
-[FI_TButton setObjectValue:];
-[FI_TButton setTitle:];
-[FI_TButton setAttributedTitle:];
-[FI_TButton alternateTitleColor];
-[FI_TButton updateAlternateTitleColor];
-[FI_TButton setAlternateTitleColor:];
-[FI_TButton setAlternateTitle:];
-[FI_TButton setAttributedAlternateTitle:];
-[FI_TButton setMaxSize:];
-[FI_TButton setMinSize:];
-[FI_TButton acceptsFirstMouse];
-[FI_TButton setAcceptsFirstMouse:];
-[FI_TButton acceptsFirstMouse:];
-[FI_TButton copyButton];
-[FI_TButton setControlSize:];
-[FI_TButton controlSize];
-[FI_TButton setFrameSize:];
-[FI_TButton setBoundsSize:];
-[FI_TButton setEnabled:];
-[FI_TButton _windowChangedKeyState];
-[FI_TButton setAccessibilityElement:];
-[FI_TButton intrinsicContentSize];
-[FI_TButton bestFitSelectorForStringSet:attributes:extraContentInsets:];
-[FI_TButton setTitleStringSet:extraContentInsets:];
-[FI_TButton setAlternateTitleStringSet:extraContentInsets:];
-[FI_TButton maxSize];
-[FI_TButton minSize];

@end

@interface FI_TButtonCell : NSButtonCell {
    /* instance variables */
    c _acceptsFirstMouse;
}

@property (Tc,V_acceptsFirstMouse) acceptsFirstMouse;

/* instance methods */
-[FI_TButtonCell initWithCoder:];
-[FI_TButtonCell initTextCell:];
-[FI_TButtonCell initImageCell:];
-[FI_TButtonCell initCommon];
-[FI_TButtonCell nextState];
-[FI_TButtonCell acceptsFirstMouseFE:inRect:ofView:];
-[FI_TButtonCell acceptsFirstMouse];
-[FI_TButtonCell setAcceptsFirstMouse:];

@end

@interface FI_TCircularProgressLayer : FI_TLayer {
    /* instance variables */
    d _endAngle;
    d _animationDuration;
    {TNSRef<NSColor, void>="fRef"@"NSColor"} _fillColor;
    B _progressAnimationCompleted;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _progressDidCompleteHandler;
}

@property (Td,V_endAngle) endAngle;
@property (Td,D,N) fractionComplete;
@property (Td,N,V_animationDuration) animationDuration;
@property (T@"NSColor",&,D,N) fillColor;
@property (TB,R,D,N) isProgressAnimationCompleted;

/* class methods */
+[FI_TCircularProgressLayer needsDisplayForKey:];

/* instance methods */
-[FI_TCircularProgressLayer init];
-[FI_TCircularProgressLayer initWithLayer:];
-[FI_TCircularProgressLayer actionForKey:];
-[FI_TCircularProgressLayer setEndAngleAnimated:];
-[FI_TCircularProgressLayer fractionComplete];
-[FI_TCircularProgressLayer setFractionComplete:];
-[FI_TCircularProgressLayer setFillColor:];
-[FI_TCircularProgressLayer fillColor];
-[FI_TCircularProgressLayer drawInContext:];
-[FI_TCircularProgressLayer setProgressDidCompleteHandler:];
-[FI_TCircularProgressLayer isProgressAnimationCompleted];
-[FI_TCircularProgressLayer callProgressAnimationDidCompleteHandlerIfNeeded];
-[FI_TCircularProgressLayer endAngle];
-[FI_TCircularProgressLayer setEndAngle:];
-[FI_TCircularProgressLayer animationDuration];
-[FI_TCircularProgressLayer setAnimationDuration:];

@end

@interface FI_TCollectionView : NSCollectionView <TMarkTornDown> {
    /* instance variables */
    {TNSWeakPtr<NSObject<TCollectionViewDelegateProtocol>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakCollectionViewDelegate;
    B tornDown;
}

@property (T@"NSObject<TCollectionViewDelegateProtocol>",W,N) collectionViewDelegate;
@property (TB,GisTornDown,VtornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TCollectionView initWithCoder:];
-[FI_TCollectionView initWithFrame:];
-[FI_TCollectionView initCommon];
-[FI_TCollectionView aboutToTearDown];
-[FI_TCollectionView _collectionViewSupports10_11Features];
-[FI_TCollectionView _allowsDropOnBackground];
-[FI_TCollectionView collectionViewDelegate];
-[FI_TCollectionView setCollectionViewDelegate:];
-[FI_TCollectionView viewWillMoveToWindow:];
-[FI_TCollectionView viewDidMoveToWindow];
-[FI_TCollectionView viewWillMoveToSuperview:];
-[FI_TCollectionView viewDidMoveToSuperview];
-[FI_TCollectionView viewDidChangeBackingProperties];
-[FI_TCollectionView intrinsicContentSize];
-[FI_TCollectionView layout];
-[FI_TCollectionView rightMouseDown:];
-[FI_TCollectionView mouseDown:];
-[FI_TCollectionView mouseDragged:];
-[FI_TCollectionView mouseUp:];
-[FI_TCollectionView keyDown:];
-[FI_TCollectionView quickLookWithEvent:];
-[FI_TCollectionView numberOfItems];
-[FI_TCollectionView indexPathForNode:];
-[FI_TCollectionView indexPathForSectionIndex:];
-[FI_TCollectionView indexPathForIconView:];
-[FI_TCollectionView nodeForIndexPath:];
-[FI_TCollectionView nodeForSectionIndex:];
-[FI_TCollectionView nodeForIconView:];
-[FI_TCollectionView nodeAtPoint:];
-[FI_TCollectionView iconViewForIndexPath:];
-[FI_TCollectionView iconViewForNode:];
-[FI_TCollectionView popoverAnchorViewForNode:];
-[FI_TCollectionView enumerateAvailableItemsUsingBlock:];
-[FI_TCollectionView draggingEntered:];
-[FI_TCollectionView updateDraggingItemsForDrag:];
-[FI_TCollectionView draggingUpdated:];
-[FI_TCollectionView prepareForDragOperation:];
-[FI_TCollectionView performDragOperation:];
-[FI_TCollectionView concludeDragOperation:];
-[FI_TCollectionView draggingExited:];
-[FI_TCollectionView draggingEnded:];
-[FI_TCollectionView wantsPeriodicDraggingUpdates];
-[FI_TCollectionView draggingEntered:dropTargetView:];
-[FI_TCollectionView updateDraggingItemsForDrag:dropTargetView:];
-[FI_TCollectionView draggingUpdated:dropTargetView:];
-[FI_TCollectionView prepareForDragOperation:dropTargetView:];
-[FI_TCollectionView performDragOperation:dropTargetView:];
-[FI_TCollectionView concludeDragOperation:dropTargetView:];
-[FI_TCollectionView draggingExited:dropTargetView:];
-[FI_TCollectionView draggingEnded:dropTargetView:];
-[FI_TCollectionView isTornDown];
-[FI_TCollectionView setTornDown:];

@end

@interface FI_TCollectionViewItem : NSCollectionViewItem <TMarkTornDown> {
    /* instance variables */
    B tornDown;
}

@property (T@"NSView<TCollectionViewItemViewProtocol>",&) view;
@property (TB,GisTornDown,VtornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TCollectionViewItem dealloc];
-[FI_TCollectionViewItem aboutToTearDown];
-[FI_TCollectionViewItem prepareForReuse];
-[FI_TCollectionViewItem view];
-[FI_TCollectionViewItem setView:];
-[FI_TCollectionViewItem viewNoLoad];
-[FI_TCollectionViewItem _viewControllerSupports10_10Features];
-[FI_TCollectionViewItem setUseActiveAppearance:];
-[FI_TCollectionViewItem node];
-[FI_TCollectionViewItem _setLayoutAttributes:];
-[FI_TCollectionViewItem isTornDown];
-[FI_TCollectionViewItem setTornDown:];

@end

@interface FI_TColumnCellView : FI_TListNameCellView

/* class methods */
+[FI_TColumnCellView contentInsets];
+[FI_TColumnCellView interItemSpacing];

@end

@interface FI_TColumnGroupHeaderCellView : NSTableCellView {
    /* instance variables */
    B _isInFloatingHeader;
}

@property (TB,N,GisInFloatingHeader,V_isInFloatingHeader) inFloatingHeader;
@property (T@"NSImage",&,D,N) tagImage;

/* instance methods */
-[FI_TColumnGroupHeaderCellView initWithFrame:withGroupTextField:];
-[FI_TColumnGroupHeaderCellView setInFloatingHeader:];
-[FI_TColumnGroupHeaderCellView tagImage];
-[FI_TColumnGroupHeaderCellView setTagImage:];
-[FI_TColumnGroupHeaderCellView updateLayer];
-[FI_TColumnGroupHeaderCellView layout];
-[FI_TColumnGroupHeaderCellView isInFloatingHeader];

@end

@interface FI_TColumnGroupHeaderRowView : NSTableRowView

/* instance methods */
-[FI_TColumnGroupHeaderRowView initWithFrame:];
-[FI_TColumnGroupHeaderRowView setTargetForDropOperation:];
-[FI_TColumnGroupHeaderRowView updateLayer];
-[FI_TColumnGroupHeaderRowView updateCellView];

@end

@interface FI_TColumnNameTextField : FI_TTextField {
    /* instance variables */
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _renameFunc;
    B _becomingFirstResponder;
    B _shouldEdit;
}

@property (TB,N,V_shouldEdit) shouldEdit;

/* class methods */
+[FI_TColumnNameTextField cellClass];

/* instance methods */
-[FI_TColumnNameTextField setRenameFunc:];
-[FI_TColumnNameTextField acceptsFirstResponder];
-[FI_TColumnNameTextField becomeFirstResponder];
-[FI_TColumnNameTextField shouldEdit];
-[FI_TColumnNameTextField setShouldEdit:];

@end

@interface FI_TColumnNameTextFieldCell : FI_TTextCell

/* instance methods */
-[FI_TColumnNameTextFieldCell isSelected];
-[FI_TColumnNameTextFieldCell _accessibilityUseConvenienceAPI];
-[FI_TColumnNameTextFieldCell accessibilityAttributeNames];
-[FI_TColumnNameTextFieldCell accessibilityAttributeValue:];
-[FI_TColumnNameTextFieldCell accessibilityIsAttributeSettable:];
-[FI_TColumnNameTextFieldCell accessibilityActionNames];
-[FI_TColumnNameTextFieldCell accessibilityActionDescription:];
-[FI_TColumnNameTextFieldCell accessibilityPerformAction:];

@end

@interface FI_TColumnPreviewController : FI_TViewController <TCoalescingNodeObserverProtocol, TTrackingAreaOwnerProtocol> {
    /* instance variables */
    @"FI_TColumnPreviewViewController" _previewViewController;
    @"FI_TColumnPreviewHeaderViewController" _headerViewController;
    @"FI_TColumnPreviewInfoViewController" _infoViewController;
    @"NSStackView" _stackView;
    @"NSLayoutConstraint" _metaTitleWidthConstraint;
    {TNSRef<NSArray<FI_TBaseInfoWindowViewController *>, void>="fRef"@"NSArray"} _viewControllers;
    {shared_ptr<TCoalescingNodeObserverCocoaBridge>="__ptr_"^{TCoalescingNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _nodeObserver;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _targetInfoNodes;
    I _targetInfoNodeNotificationOptions;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _viewDidMoveToSuperviewObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _viewDidMoveToWindowObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _clipViewBoundsChangedObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _frameChangedObserver;
    {TNSRef<FI_TContainerLayoutManager, void>="fRef"@"FI_TContainerLayoutManager"} _containerLayoutManager;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _contentInsetsDidChangeObserver;
    {TNSRef<NSArray<NSLayoutConstraint *>, void>="fRef"@"NSArray"} _layoutConstraints;
    {TNSWeakPtr<NSLayoutConstraint, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _minHeightLayoutConstraint;
    B _inColumnView;
    {TNSRef<FI_TPreviewOptions, void>="fRef"@"FI_TPreviewOptions"} _previewOptions;
}

@property (T@"FI_TContainerLayoutManager",&,N) containerLayoutManager;
@property (T@"FI_TPreviewOptions",&,D,N) previewOptions;
@property (TB,N,V_inColumnView) inColumnView;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TColumnPreviewController initWithContainerLayoutManager:];
-[FI_TColumnPreviewController initCommon];
-[FI_TColumnPreviewController aboutToTearDown];
-[FI_TColumnPreviewController viewLoaded];
-[FI_TColumnPreviewController nibName];
-[FI_TColumnPreviewController targetInfoNodes];
-[FI_TColumnPreviewController setTargetInfoNodes:];
-[FI_TColumnPreviewController setBrowserTargetNode:];
-[FI_TColumnPreviewController viewDidMoveToSuperview];
-[FI_TColumnPreviewController viewDidMoveToWindow];
-[FI_TColumnPreviewController updateMinHeightConstraintForView:];
-[FI_TColumnPreviewController updateSubviewContentInsets:];
-[FI_TColumnPreviewController containerLayoutManager];
-[FI_TColumnPreviewController setContainerLayoutManager:];
-[FI_TColumnPreviewController browserScrollViewForScrollView:];
-[FI_TColumnPreviewController columnViewHorizontalScrollerHeight:];
-[FI_TColumnPreviewController updateScrollStateForContent];
-[FI_TColumnPreviewController updateQuickActionsPocketInScrollView:];
-[FI_TColumnPreviewController visibleRectForScrollView:];
-[FI_TColumnPreviewController shouldShowScrollBarsForVisibleHeight:];
-[FI_TColumnPreviewController shouldShowMagicPocketLine:];
-[FI_TColumnPreviewController handleNodePropertyChanges:];
-[FI_TColumnPreviewController coalescingNodeObserver:bulkNodesChanged:];
-[FI_TColumnPreviewController coalescingNodeObserver:bulkNodesDeleted:];
-[FI_TColumnPreviewController coalescingNodeObserver:nodesGoingAway:];
-[FI_TColumnPreviewController coalescingNodeObserver:aliasesTargetChanged:];
-[FI_TColumnPreviewController coalescingNodeObserver:nodeMDAttributeChanged:attributes:isDisplayAttributes:];
-[FI_TColumnPreviewController setShowSmallThumbnail:];
-[FI_TColumnPreviewController setPreviewOptions:];
-[FI_TColumnPreviewController inColumnView];
-[FI_TColumnPreviewController setInColumnView:];

@end

@interface FI_TColumnPreviewHeaderViewController : FI_TBaseInfoWindowViewController {
    /* instance variables */
    @"FI_TPropertyColumnPreviewSmallIconController" _iconController;
    @"FI_TPropertyColumnPreviewNameController" _nameController;
    @"FI_TPropertyColumnPreviewKindAndSizeController" _kindAndSizeController;
    @"NSStackView" _textVerticalStackView;
    @"NSLayoutConstraint" _nameTopConstraint;
    @"NSLayoutConstraint" _nameHeightConstraint;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _nameTextAlignmentBinder;
}

@property (Tq,R,D,N) nameKindTextAlignment;
@property (Td,R,D,N) nameFontSize;
@property (TB,D,N) showSmallThumbnail;
@property (T{TFENode=^{OpaqueNodeRef}},N) browserTargetNode;

/* class methods */
+[FI_TColumnPreviewHeaderViewController keyPathsForValuesAffectingNameFontSize];
+[FI_TColumnPreviewHeaderViewController keyPathsForValuesAffectingNameKindTextAlignment];

/* instance methods */
-[FI_TColumnPreviewHeaderViewController dealloc];
-[FI_TColumnPreviewHeaderViewController aboutToTearDown];
-[FI_TColumnPreviewHeaderViewController viewLoaded];
-[FI_TColumnPreviewHeaderViewController loadValueControllers];
-[FI_TColumnPreviewHeaderViewController notificationOptionsForNodes:];
-[FI_TColumnPreviewHeaderViewController targetNodesChanged];
-[FI_TColumnPreviewHeaderViewController nameFontSize];
-[FI_TColumnPreviewHeaderViewController nameKindTextAlignment];
-[FI_TColumnPreviewHeaderViewController showSmallThumbnail];
-[FI_TColumnPreviewHeaderViewController setShowSmallThumbnail:];
-[FI_TColumnPreviewHeaderViewController browserTargetNode];
-[FI_TColumnPreviewHeaderViewController setBrowserTargetNode:];

@end

@interface FI_TColumnPreviewInfoViewController : FI_TBaseInfoWindowViewController {
    /* instance variables */
    @"FI_TPropertyICloudShareOwnerController" _iCloudShareOwnerController;
    @"FI_TPropertyColumnPreviewCreationDateController" _createDateController;
    @"FI_TPropertyColumnPreviewModificationDateController" _modDateController;
    @"FI_TPropertyColumnPreviewLastOpenedDateController" _lastOpenedDateController;
    @"FI_TPropertyShortVersionController" _versionController;
    @"FI_TColumnPreviewSpotlightMetaDataController" _spotightMetaDataController;
    @"FI_TColumnPreviewPropertyTaggingTokenFieldController" _taggingController;
    @"NSStackView" _stackView;
    @"FI_TButton" _expandButton;
    {TNSRef<FI_TPreviewOptions, void>="fRef"@"FI_TPreviewOptions"} _previewOptions;
    B _isRetargeting;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _activeOptionsObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _filteredDeltaDidChange;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _arrangedMetadataViewDidChange;
    {TriStateBool="fState"i} _wasCollapsedBeforeEditing;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _editingOptionsObserver;
}

@property (T@"FI_TPreviewOptions",&,D,N) previewOptions;
@property (TB,R,N) shouldBeVisible;

/* instance methods */
-[FI_TColumnPreviewInfoViewController viewLoaded];
-[FI_TColumnPreviewInfoViewController loadValueControllers];
-[FI_TColumnPreviewInfoViewController aboutToTearDown];
-[FI_TColumnPreviewInfoViewController shouldBeVisible];
-[FI_TColumnPreviewInfoViewController updateSeparatorsInStackViews];
-[FI_TColumnPreviewInfoViewController notificationOptionsForNodes:];
-[FI_TColumnPreviewInfoViewController configureMinRowCount:maxRowCount:];
-[FI_TColumnPreviewInfoViewController setPreviewOptions:];
-[FI_TColumnPreviewInfoViewController applyPreviewOptions];
-[FI_TColumnPreviewInfoViewController updateFilters];
-[FI_TColumnPreviewInfoViewController previewOptions];
-[FI_TColumnPreviewInfoViewController userSelectedKeysDidChange];
-[FI_TColumnPreviewInfoViewController optionsDidChangeEditMode];
-[FI_TColumnPreviewInfoViewController targetNodesChanging];
-[FI_TColumnPreviewInfoViewController targetNodesChanged];
-[FI_TColumnPreviewInfoViewController refresh];
-[FI_TColumnPreviewInfoViewController configureForEditing:];
-[FI_TColumnPreviewInfoViewController updateExpandButtonState];
-[FI_TColumnPreviewInfoViewController possibleHiddenAttributes];
-[FI_TColumnPreviewInfoViewController canShowMoreOrLess];
-[FI_TColumnPreviewInfoViewController configureExpandingButton];
-[FI_TColumnPreviewInfoViewController addConstraintsToAvoidOverlapsInStackViewAnimations];
-[FI_TColumnPreviewInfoViewController expandToggle:];

@end

@interface FI_TColumnPreviewPropertyTaggingTokenFieldController : FI_TPropertyTaggingTokenFieldController {
    /* instance variables */
    {TNSRef<NSString, void>="fRef"@"NSString"} _previewOptionKey;
    B _userDisabled;
}

@property (T@"NSString",R,&,D,N) previewOptionKey;
@property (TB,N,GisUserDisabled,V_userDisabled) userDisabled;

/* class methods */
+[FI_TColumnPreviewPropertyTaggingTokenFieldController keyPathsForValuesAffectingShouldBeVisible];

/* instance methods */
-[FI_TColumnPreviewPropertyTaggingTokenFieldController initCommon];
-[FI_TColumnPreviewPropertyTaggingTokenFieldController viewLoaded];
-[FI_TColumnPreviewPropertyTaggingTokenFieldController previewOptionKey];
-[FI_TColumnPreviewPropertyTaggingTokenFieldController isApplicableToNodes:];
-[FI_TColumnPreviewPropertyTaggingTokenFieldController shouldBeVisible];
-[FI_TColumnPreviewPropertyTaggingTokenFieldController updateDisabledStateForKeys:];
-[FI_TColumnPreviewPropertyTaggingTokenFieldController isUserDisabled];
-[FI_TColumnPreviewPropertyTaggingTokenFieldController setUserDisabled:];

@end

@interface FI_TColumnPreviewSpotlightAttributesExtractor : FI_ISpotlightAttributesExtractor {
    /* instance variables */
    {TNSRef<NSArray<NSString *>, void>="fRef"@"NSArray"} _queryAttributes;
    {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} _queryAttributesLock;
}

@property (T@"NSArray",&,D,N) queryAttributes;

/* instance methods */
-[FI_TColumnPreviewSpotlightAttributesExtractor init];
-[FI_TColumnPreviewSpotlightAttributesExtractor attributeNamesForNode:];
-[FI_TColumnPreviewSpotlightAttributesExtractor attributeNamesForNodes:];
-[FI_TColumnPreviewSpotlightAttributesExtractor queryAttributes];
-[FI_TColumnPreviewSpotlightAttributesExtractor setQueryAttributes:];

@end

@interface FI_TColumnPreviewSpotlightMetaDataController : FI_TSpotlightMetaDataController {
    /* instance variables */
    {TNSRef<FI_TPreviewOptions, void>="fRef"@"FI_TPreviewOptions"} _previewOptions;
    B _onlyShowUserSelected;
}

@property (T@"FI_TPreviewOptions",&,D,N) previewOptions;
@property (T@"FI_TSpotlightMetaDataStackView",R,&,D,N) stackView;
@property (TB,N,V_onlyShowUserSelected) onlyShowUserSelected;

/* instance methods */
-[FI_TColumnPreviewSpotlightMetaDataController initCommon];
-[FI_TColumnPreviewSpotlightMetaDataController isApplicableToNodes:];
-[FI_TColumnPreviewSpotlightMetaDataController viewLoaded];
-[FI_TColumnPreviewSpotlightMetaDataController stackView];
-[FI_TColumnPreviewSpotlightMetaDataController setPreviewOptions:];
-[FI_TColumnPreviewSpotlightMetaDataController updateFilters];
-[FI_TColumnPreviewSpotlightMetaDataController onlyShowUserSelected];
-[FI_TColumnPreviewSpotlightMetaDataController setOnlyShowUserSelected:];

@end

@interface FI_TColumnPreviewViewController : FI_TBaseInfoWindowViewController {
    /* instance variables */
    @"FI_TColumnQLPreviewViewController" _qlPreviewViewController;
    {TNSWeakPtr<NSLayoutConstraint, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _maxRelativeHeightConstraint;
    {TNSWeakPtr<NSLayoutConstraint, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _heightHintConstraint;
}

@property (TB,D,N,GisApplicableToUI) applicableToUI;
@property (T{TFENode=^{OpaqueNodeRef}},N) browserTargetNode;

/* instance methods */
-[FI_TColumnPreviewViewController loadValueControllers];
-[FI_TColumnPreviewViewController targetNodesChanged];
-[FI_TColumnPreviewViewController isApplicableToUI];
-[FI_TColumnPreviewViewController setApplicableToUI:];
-[FI_TColumnPreviewViewController browserTargetNode];
-[FI_TColumnPreviewViewController setBrowserTargetNode:];
-[FI_TColumnPreviewViewController updateRelativeHeightConstraintForView:];

@end

@interface FI_TColumnQLPreviewViewController : FI_TPropertyQLPreviewViewController {
    /* instance variables */
    B _isApplicableToUI;
}

@property (TB,N,GisApplicableToUI,V_isApplicableToUI) applicableToUI;

/* class methods */
+[FI_TColumnQLPreviewViewController keyPathsForValuesAffectingShouldBeVisible];

/* instance methods */
-[FI_TColumnQLPreviewViewController initCommon];
-[FI_TColumnQLPreviewViewController viewLoaded];
-[FI_TColumnQLPreviewViewController dealloc];
-[FI_TColumnQLPreviewViewController qlPreviewView];
-[FI_TColumnQLPreviewViewController isApplicableToNodes:];
-[FI_TColumnQLPreviewViewController shouldBeVisible];
-[FI_TColumnQLPreviewViewController isApplicableToUI];
-[FI_TColumnQLPreviewViewController setApplicableToUI:];

@end

@interface FI_TColumnRowView : NSTableRowView

@end

@interface FI_TColumnView : NSBrowser {
    /* instance variables */
    B _shouldIgnoreNextDoClick;
    B _shouldPerformDoClickOnMouseUp;
    q _targetColumn;
    q _targetRow;
    Q _targetDropOperation;
    Q _dragOperation;
}

@property (T@"NSObject<TColumnViewDelegate>",W) delegate;
@property (TB,N,V_shouldIgnoreNextDoClick) shouldIgnoreNextDoClick;
@property (TB,N,V_shouldPerformDoClickOnMouseUp) shouldPerformDoClickOnMouseUp;

/* class methods */
+[FI_TColumnView browserColumnViewClass];
+[FI_TColumnView browserTableViewClass];
+[FI_TColumnView setGlobalGroupingForAllColumns:];
+[FI_TColumnView tableColumnViewControllerClass];

/* instance methods */
-[FI_TColumnView setFrame:];
-[FI_TColumnView controller];
-[FI_TColumnView delegate];
-[FI_TColumnView setDelegate:];
-[FI_TColumnView wantsUpdateLayer];
-[FI_TColumnView indexForBrowserTableView:];
-[FI_TColumnView browserTableViewAtIndex:];
-[FI_TColumnView setFocusOnColumn:];
-[FI_TColumnView acceptsFirstResponder];
-[FI_TColumnView shouldDelayWindowOrderingForEvent:];
-[FI_TColumnView viewWillMoveToWindow:];
-[FI_TColumnView viewDidMoveToWindow];
-[FI_TColumnView viewWillMoveToSuperview:];
-[FI_TColumnView viewDidMoveToSuperview];
-[FI_TColumnView viewDidChangeBackingProperties];
-[FI_TColumnView setLastColumn:];
-[FI_TColumnView loadColumnZero];
-[FI_TColumnView addColumn];
-[FI_TColumnView addColumnForItem:];
-[FI_TColumnView _ensureValidSelection];
-[FI_TColumnView doClick:];
-[FI_TColumnView doDoubleClick:];
-[FI_TColumnView draggingEntered:];
-[FI_TColumnView updateDraggingItemsForDrag:];
-[FI_TColumnView draggingExited:];
-[FI_TColumnView draggingEnded:];
-[FI_TColumnView cancelDropFeedback];
-[FI_TColumnView idealWidthForColumn:];
-[FI_TColumnView setColumnWidthToIdealWidth:];
-[FI_TColumnView reloadColumn:];
-[FI_TColumnView isDropCandidateAtRow:column:];
-[FI_TColumnView selectRowIndexes:inColumn:];
-[FI_TColumnView _collapseAutoExpandedItems];
-[FI_TColumnView _drawDropHighlight];
-[FI_TColumnView _setDropTargetColumn:targetRow:targetDropOperation:dragOperation:];
-[FI_TColumnView shouldIgnoreNextDoClick];
-[FI_TColumnView setShouldIgnoreNextDoClick:];
-[FI_TColumnView shouldPerformDoClickOnMouseUp];
-[FI_TColumnView setShouldPerformDoClickOnMouseUp:];

@end

@interface FI_TColumnViewController : FI_TBrowserViewController <FIAliasResolution, TColumnViewDelegate, TDuplicateTaskDelegateProtocol, TListNameFieldDelegate> {
    /* instance variables */
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _draggingSourceContainer;
    B _selectedItemNeedsPreviewView;
    {TNSRef<FI_TColumnPreviewController, void>="fRef"@"FI_TColumnPreviewController"} _previewViewController;
    B _showIcons;
    B _showPreviewColumn;
    B _showsSize;
    B _configuring;
    B _resizingAllColumns;
    B _forwardKeydownsToNextColumn;
    B _delayedOpening;
    i _arrangeBy;
    {TAliasesTargets="fMap"{map<TFENode, std::__1::pair<unsigned long, TFENode>, std::__1::less<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::pair<unsigned long, TFENode> > > >="__tree_"{__tree<std::__1::__value_type<TFENode, std::__1::pair<unsigned long, TFENode> >, std::__1::__map_value_compare<TFENode, std::__1::__value_type<TFENode, std::__1::pair<unsigned long, TFENode> >, std::__1::less<TFENode>, true>, std::__1::allocator<std::__1::__value_type<TFENode, std::__1::pair<unsigned long, TFENode> > > >="__begin_node_"^{__tree_end_node<std::__1::__tree_node_base<void *> *>}"__pair1_"{__compressed_pair<std::__1::__tree_end_node<std::__1::__tree_node_base<void *> *>, std::__1::allocator<std::__1::__tree_node<std::__1::__value_type<TFENode, std::__1::pair<unsigned long, TFENode> >, void *> > >="__value_"{__tree_end_node<std::__1::__tree_node_base<void *> *>="__left_"^{__tree_node_base<void *>}}}"__pair3_"{__compressed_pair<unsigned long, std::__1::__map_value_compare<TFENode, std::__1::__value_type<TFENode, std::__1::pair<unsigned long, TFENode> >, std::__1::less<TFENode>, true> >="__value_"Q}}}} _resolvedAliasTable;
    ^{StColumnOptimizer={TColumnOptimizerContainers={__tree<std::__1::__value_type<std::__1::pair<long, TFENode>, short>, std::__1::__map_value_compare<std::__1::pair<long, TFENode>, std::__1::__value_type<std::__1::pair<long, TFENode>, short>, std::__1::greater<std::__1::pair<long, TFENode> >, true>, std::__1::allocator<std::__1::__value_type<std::__1::pair<long, TFENode>, short> > >=^{__tree_end_node<std::__1::__tree_node_base<void *> *>}{__compressed_pair<std::__1::__tree_end_node<std::__1::__tree_node_base<void *> *>, std::__1::allocator<std::__1::__tree_node<std::__1::__value_type<std::__1::pair<long, TFENode>, short>, void *> > >={__tree_end_node<std::__1::__tree_node_base<void *> *>=^{__tree_node_base<void *>}}}{__compressed_pair<unsigned long, std::__1::__map_value_compare<std::__1::pair<long, TFENode>, std::__1::__value_type<std::__1::pair<long, TFENode>, short>, std::__1::greater<std::__1::pair<long, TFENode> >, true> >=Q}}}{TNSRef<FI_TColumnViewController, void>=@}^{StColumnOptimizer}BBBBB} _optimizer;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _brokenAlias;
    {TNSRef<NSTimer, void>="fRef"@"NSTimer"} _delayedContainerSynchingTimer;
    {TColumnOptimizerContainers="__tree_"{__tree<std::__1::__value_type<std::__1::pair<long, TFENode>, short>, std::__1::__map_value_compare<std::__1::pair<long, TFENode>, std::__1::__value_type<std::__1::pair<long, TFENode>, short>, std::__1::greater<std::__1::pair<long, TFENode> >, true>, std::__1::allocator<std::__1::__value_type<std::__1::pair<long, TFENode>, short> > >="__begin_node_"^{__tree_end_node<std::__1::__tree_node_base<void *> *>}"__pair1_"{__compressed_pair<std::__1::__tree_end_node<std::__1::__tree_node_base<void *> *>, std::__1::allocator<std::__1::__tree_node<std::__1::__value_type<std::__1::pair<long, TFENode>, short>, void *> > >="__value_"{__tree_end_node<std::__1::__tree_node_base<void *> *>="__left_"^{__tree_node_base<void *>}}}"__pair3_"{__compressed_pair<unsigned long, std::__1::__map_value_compare<std::__1::pair<long, TFENode>, std::__1::__value_type<std::__1::pair<long, TFENode>, short>, std::__1::greater<std::__1::pair<long, TFENode> >, true> >="__value_"Q}}} _delayedContainers;
    {shared_ptr<TColumnPreviewQTEjectHelper>="__ptr_"^{TColumnPreviewQTEjectHelper}"__cntrl_"^{__shared_weak_count}} _ejectHelper;
    q _columnIndexOriginatingDrag;
    {TNSRef<NSFont, void>="fRef"@"NSFont"} _cellViewFont;
    B _nextSelectionAllowsRetarget;
    B _settingSelectionPath;
    B _bumpedIn;
    {TNSWeakPtr<FI_TRunAfterHelper, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _showDelayedPreviewToken;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _adjustColumnWidthAutomaticallyObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _userDidResizeColumnsObserver;
    B _editing;
}

@property (TB,N,V_showIcons) showIcons;
@property (TB,N,V_showPreviewColumn) showPreviewColumn;
@property (TB,N,V_showsSize) showsSize;
@property (TB,N,V_delayedOpening) delayedOpening;
@property (Ti,N,V_arrangeBy) arrangeBy;
@property (Td,N) preferredColumnWidth;
@property (T@"FI_TColumnPreviewController",R,&,D,N) previewViewController;
@property (TB,N,V_nextSelectionAllowsRetarget) nextSelectionAllowsRetarget;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;
@property (TB,N,GisEditing,V_editing) editing;

/* class methods */
+[FI_TColumnViewController makeColumnCellViewForBrowserTableView:];

/* instance methods */
-[FI_TColumnViewController initCommon];
-[FI_TColumnViewController viewLoaded];
-[FI_TColumnViewController killDelayedContainerSynchingTimer];
-[FI_TColumnViewController aboutToTearDown];
-[FI_TColumnViewController nibName];
-[FI_TColumnViewController viewToOverlayForLoadingUI];
-[FI_TColumnViewController itemCountForLoadingUI];
-[FI_TColumnViewController makeBrowserViewFirstResponder];
-[FI_TColumnViewController browserViewState];
-[FI_TColumnViewController restoreBrowserViewState:];
-[FI_TColumnViewController viewStyle];
-[FI_TColumnViewController setGrouping:];
-[FI_TColumnViewController setOptimizer:];
-[FI_TColumnViewController shouldShowChildrenForNode:];
-[FI_TColumnViewController parentNodeForColumn:];
-[FI_TColumnViewController containerForColumn:];
-[FI_TColumnViewController childrenCountOfNode:];
-[FI_TColumnViewController isGroupRow:inColumn:];
-[FI_TColumnViewController childAtIndex:ofColumnContainer:];
-[FI_TColumnViewController nodeAtIndex:];
-[FI_TColumnViewController nodeAtPoint:includeTarget:];
-[FI_TColumnViewController itemAtIndex:inColumn:];
-[FI_TColumnViewController nodeAtIndex:inColumn:];
-[FI_TColumnViewController nodeOrContainerAtIndex:inColumn:];
-[FI_TColumnViewController getNodes:fromSet:forColumn:upTo:];
-[FI_TColumnViewController getSelectedNodesFromView:inColumn:upTo:];
-[FI_TColumnViewController getSelectedNodesFromView:upTo:];
-[FI_TColumnViewController getSelectedNodes:inColumn:];
-[FI_TColumnViewController getSelectedNodes:forContainer:upTo:];
-[FI_TColumnViewController getSelectedNodesInFocus:upTo:];
-[FI_TColumnViewController getTargetSelection:includeTarget:upTo:];
-[FI_TColumnViewController includeTargetForCommandSelector:];
-[FI_TColumnViewController getCommandTarget:outNodes:upTo:];
-[FI_TColumnViewController unwindOpenCloseContainers];
-[FI_TColumnViewController openContainers:];
-[FI_TColumnViewController closeContainers:];
-[FI_TColumnViewController syncTargetPath:];
-[FI_TColumnViewController delayedContainerSynching];
-[FI_TColumnViewController syncPathWithColumns:delayOpening:forwardKeydownsToNextColumn:];
-[FI_TColumnViewController invalidateThumbnailForKeyNodes:];
-[FI_TColumnViewController computeTargetPathsFor:];
-[FI_TColumnViewController saveTransientViewState];
-[FI_TColumnViewController restoreTransientViewState];
-[FI_TColumnViewController setBrowserIsShowingICloud];
-[FI_TColumnViewController openTarget];
-[FI_TColumnViewController aboutToDestroyBrowserView];
-[FI_TColumnViewController closeTarget];
-[FI_TColumnViewController browserRoot];
-[FI_TColumnViewController trimPath:forNode:];
-[FI_TColumnViewController selectedColumn];
-[FI_TColumnViewController isPreviewColumn:];
-[FI_TColumnViewController adjustPreviewColumnWidth];
-[FI_TColumnViewController columnWithKeyboardFocus];
-[FI_TColumnViewController setFocusToColumn:];
-[FI_TColumnViewController selectAll:];
-[FI_TColumnViewController shouldDelayNextPreviewPaneRetargetForCurrentKey:];
-[FI_TColumnViewController handleKeyDown:currentKey:];
-[FI_TColumnViewController alias:resolvedAs:temporaryNode:];
-[FI_TColumnViewController currentNode];
-[FI_TColumnViewController indexForNode:];
-[FI_TColumnViewController indexForNode:inColumn:];
-[FI_TColumnViewController indexForNode:getColumn:];
-[FI_TColumnViewController containsNode:];
-[FI_TColumnViewController isItem:expandedAtRow:column:];
-[FI_TColumnViewController nodesWithViews];
-[FI_TColumnViewController popoverAnchorViewForNode:];
-[FI_TColumnViewController includeBadgeInIconImage];
-[FI_TColumnViewController reloadIconsInView];
-[FI_TColumnViewController handleMoveToTrashCommand:immediately:];
-[FI_TColumnViewController updateSubviewContentInsets:];
-[FI_TColumnViewController setSelectedItems:inColumn:byExtendingSelection:];
-[FI_TColumnViewController setSelectedNodes:byExtendingSelection:];
-[FI_TColumnViewController browser:selectionIndexesForProposedSelection:inColumn:];
-[FI_TColumnViewController selectAllNodes];
-[FI_TColumnViewController getVisibleNodes:];
-[FI_TColumnViewController nodeIsSelected:];
-[FI_TColumnViewController updateScrollPosition];
-[FI_TColumnViewController itemCount];
-[FI_TColumnViewController selectedNodesCount];
-[FI_TColumnViewController selectedNodesCountInFocus];
-[FI_TColumnViewController typeSelectCandidateNodes];
-[FI_TColumnViewController nextNodeInViewAfter:];
-[FI_TColumnViewController rowHeightForVariableIconAndText];
-[FI_TColumnViewController frameForNode:];
-[FI_TColumnViewController iconFrameForNode:];
-[FI_TColumnViewController idealContentSize];
-[FI_TColumnViewController privateBindSettings];
-[FI_TColumnViewController updateRowHeights];
-[FI_TColumnViewController calculateIconSize];
-[FI_TColumnViewController setTextSize:];
-[FI_TColumnViewController setShowIcons:];
-[FI_TColumnViewController setShowIconPreview:];
-[FI_TColumnViewController configureRowHeight];
-[FI_TColumnViewController enumerateAvailableCellViews:];
-[FI_TColumnViewController setShowPreviewColumn:];
-[FI_TColumnViewController setArrangeBy:];
-[FI_TColumnViewController itemSelection:];
-[FI_TColumnViewController containerNodeForTarget:];
-[FI_TColumnViewController resolvedNodeForTarget:];
-[FI_TColumnViewController itemDoubleClick:];
-[FI_TColumnViewController revealNodes:select:];
-[FI_TColumnViewController deselectAllNodes];
-[FI_TColumnViewController zoomImageForNode:contentRect:];
-[FI_TColumnViewController browser:shouldEditItem:];
-[FI_TColumnViewController startEditingSelectedRow];
-[FI_TColumnViewController startEditingWithNode:renameOp:];
-[FI_TColumnViewController stopEditing:];
-[FI_TColumnViewController updateSTFEditorLocation];
-[FI_TColumnViewController editingSelectionType];
-[FI_TColumnViewController sortedGroups:forContainerNode:];
-[FI_TColumnViewController dataSourceChanged:];
-[FI_TColumnViewController reusingDataSource];
-[FI_TColumnViewController attemptToSelectPendingNodes];
-[FI_TColumnViewController updateHeaderCellView:node:];
-[FI_TColumnViewController updateDisabledStateForColumnCellView:browserTableView:node:row:];
-[FI_TColumnViewController updateColumnCellView:browserTableView:masterLayoutGuide:node:row:];
-[FI_TColumnViewController handleNodeChangedPropertyMap:forBrowserTableView:];
-[FI_TColumnViewController shouldCalculateFolderSizesForContainer:];
-[FI_TColumnViewController isInitialPopulationComplete];
-[FI_TColumnViewController columnsForContainer:upToColumn:];
-[FI_TColumnViewController previewViewController];
-[FI_TColumnViewController setInternalTargetPath:];
-[FI_TColumnViewController reloadLastColumn];
-[FI_TColumnViewController focusNode];
-[FI_TColumnViewController selectionChangedByUserAction:];
-[FI_TColumnViewController menuNeedsUpdate:];
-[FI_TColumnViewController adjustColumnWidthAutomaticallyChanged];
-[FI_TColumnViewController rootNode];
-[FI_TColumnViewController rootItemForBrowser:];
-[FI_TColumnViewController browser:numberOfChildrenOfItem:];
-[FI_TColumnViewController browser:child:ofItem:];
-[FI_TColumnViewController browser:isLeafItem:];
-[FI_TColumnViewController browser:objectValueForItem:];
-[FI_TColumnViewController showDelayedPreview];
-[FI_TColumnViewController browser:previewViewControllerForLeafItem:];
-[FI_TColumnViewController browser:headerViewControllerForItem:];
-[FI_TColumnViewController browser:shouldTypeSelectForEvent:withCurrentSearchString:];
-[FI_TColumnViewController shouldObserveOrUnobserveNode:forColumn:];
-[FI_TColumnViewController columnView:willStartUsingItem:forColumn:];
-[FI_TColumnViewController columnView:willStartUsingNode:forColumn:];
-[FI_TColumnViewController columnView:willStopUsingItem:forColumn:];
-[FI_TColumnViewController columnView:willStopUsingNodes:forColumn:];
-[FI_TColumnViewController browser:heightOfRow:inColumn:];
-[FI_TColumnViewController browser:sizeToFitWidthOfColumn:];
-[FI_TColumnViewController browser:shouldSizeColumn:forUserResize:toWidth:];
-[FI_TColumnViewController browserDidScroll:];
-[FI_TColumnViewController browser:shouldAutoExpandItem:];
-[FI_TColumnViewController selectionChanged:inColumn:];
-[FI_TColumnViewController thumbnailTargetNodeForNode:];
-[FI_TColumnViewController thumbnailTargetNodeFromContainerNode:];
-[FI_TColumnViewController columnViewConfigurationDidChange];
-[FI_TColumnViewController preferredColumnWidth];
-[FI_TColumnViewController setPreferredColumnWidth:];
-[FI_TColumnViewController makeCellViewForDragImage:inBrowserTableView:];
-[FI_TColumnViewController updateDraggingItemsForDrag:dropTargetView:];
-[FI_TColumnViewController makeDragImageForNode:inView:includeIcon:includeText:outTextFrame:];
-[FI_TColumnViewController newRestoreImageForNode:outRect:];
-[FI_TColumnViewController dragFlockLabelImageForNode:outFrame:inView:];
-[FI_TColumnViewController dragFlockIconImageForNode:atIconSize:inView:];
-[FI_TColumnViewController browser:writeRowsWithIndexes:inColumn:toPasteboard:];
-[FI_TColumnViewController browser:canDragRowsWithIndexes:inColumn:withEvent:];
-[FI_TColumnViewController mouseDown:];
-[FI_TColumnViewController browser:validateDrop:proposedRow:column:dropOperation:];
-[FI_TColumnViewController browser:acceptDrop:atRow:column:dropOperation:];
-[FI_TColumnViewController draggingSession:endedAtPoint:operation:];
-[FI_TColumnViewController selectedItemsForColumn:];
-[FI_TColumnViewController lastColumn];
-[FI_TColumnViewController lastContainerColumn];
-[FI_TColumnViewController focusedColumn];
-[FI_TColumnViewController columnView];
-[FI_TColumnViewController showIcons];
-[FI_TColumnViewController showPreviewColumn];
-[FI_TColumnViewController showsSize];
-[FI_TColumnViewController setShowsSize:];
-[FI_TColumnViewController delayedOpening];
-[FI_TColumnViewController setDelayedOpening:];
-[FI_TColumnViewController isEditing];
-[FI_TColumnViewController setEditing:];
-[FI_TColumnViewController arrangeBy];
-[FI_TColumnViewController nextSelectionAllowsRetarget];
-[FI_TColumnViewController setNextSelectionAllowsRetarget:];

@end

@interface FI_TCommandKeyValidatedItem : NSObject <NSValidatedUserInterfaceItem> {
    /* instance variables */
    : _action;
    q _tag;
}

@property (T:,R) action;
@property (Tq,R) tag;

/* instance methods */
-[FI_TCommandKeyValidatedItem initWithAction:andTag:];
-[FI_TCommandKeyValidatedItem action];
-[FI_TCommandKeyValidatedItem tag];

@end

@interface FI_TCommandValidation : NSObject

/* class methods */
+[FI_TCommandValidation validateUserInterfaceItem:forTarget:];
+[FI_TCommandValidation validateMenuItem:forTarget:];
+[FI_TCommandValidation validateCommand:forTarget:];
+[FI_TCommandValidation performIfValidated:target:];

@end

@interface FI_TContainerLayoutManager : NSObject {
    /* instance variables */
    {TNSRef<NSLayoutGuide, void>="fRef"@"NSLayoutGuide"} _searchSliceLayoutGuide;
    {TNSRef<NSLayoutGuide, void>="fRef"@"NSLayoutGuide"} _bannerLayoutGuide;
    {TNSRef<NSLayoutGuide, void>="fRef"@"NSLayoutGuide"} _pathBarLayoutGuide;
    {TNSRef<NSLayoutGuide, void>="fRef"@"NSLayoutGuide"} _bottomStatusBarLayoutGuide;
    {TNSRef<NSLayoutGuide, void>="fRef"@"NSLayoutGuide"} _browserScrollViewVerticalContentInsetsLayoutGuide;
    {TNSRef<NSLayoutGuide, void>="fRef"@"NSLayoutGuide"} _sidebarScrollViewVerticalContentInsetsLayoutGuide;
    {NSEdgeInsets="top"d"left"d"bottom"d"right"d} _browserViewContentInsets;
    {NSEdgeInsets="top"d"left"d"bottom"d"right"d} _sidebarViewContentInsets;
    {TNSWeakPtr<NSView, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakContentView;
    B _opaqueToolbar;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _sidebarInsetsDidChangeObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _browserInsetsDidChangeObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _windowDidEndLiveResizeObserver;
}

@property (T{NSEdgeInsets=dddd},N,V_browserViewContentInsets) browserViewContentInsets;
@property (T{NSEdgeInsets=dddd},N,V_sidebarViewContentInsets) sidebarViewContentInsets;
@property (T@"NSView",W,D,N) contentView;
@property (TB,N,V_opaqueToolbar) opaqueToolbar;

/* instance methods */
-[FI_TContainerLayoutManager initWithContentView:toolbarBottomAnchor:];
-[FI_TContainerLayoutManager contentView];
-[FI_TContainerLayoutManager setContentView:];
-[FI_TContainerLayoutManager updateSidebarViewContentInsets];
-[FI_TContainerLayoutManager updateBrowserViewContentInsets];
-[FI_TContainerLayoutManager dealloc];
-[FI_TContainerLayoutManager newLayoutGuideWithTopAnchor:bottomAnchor:identifier:outConstraints:];
-[FI_TContainerLayoutManager contentInsetsWithInnerRect:];
-[FI_TContainerLayoutManager searchSliceLayoutGuide];
-[FI_TContainerLayoutManager bannerLayoutGuide];
-[FI_TContainerLayoutManager pathBarLayoutGuide];
-[FI_TContainerLayoutManager bottomStatusBarLayoutGuide];
-[FI_TContainerLayoutManager browserScrollViewVerticalContentInsetsLayoutGuide];
-[FI_TContainerLayoutManager sidebarScrollViewVerticalContentInsetsLayoutGuide];
-[FI_TContainerLayoutManager opaqueToolbar];
-[FI_TContainerLayoutManager setOpaqueToolbar:];
-[FI_TContainerLayoutManager browserViewContentInsets];
-[FI_TContainerLayoutManager setBrowserViewContentInsets:];
-[FI_TContainerLayoutManager sidebarViewContentInsets];
-[FI_TContainerLayoutManager setSidebarViewContentInsets:];

@end

@interface FI_TContextMenu : NSMenu {
    /* instance variables */
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _menuDidCompleteInteractionObserver;
}

/* class methods */
+[FI_TContextMenu contextMenuWithDelegate:];
+[FI_TContextMenu clearContextMenuState];
+[FI_TContextMenu allowContextualMenuForEvent:];
+[FI_TContextMenu contextMenuClickedOnNodes:event:clickedView:browserViewController:];
+[FI_TContextMenu contextMenuClickedOnContainer:event:clickedView:browserViewController:];
+[FI_TContextMenu buildContextMenu:forContext:browserViewController:clickedView:maxItems:addServices:];
+[FI_TContextMenu handleContextMenuCommon:nodes:event:clickedView:browserViewController:addPlugIns:];
+[FI_TContextMenu handleMouseDownAsRightMouseDown:];
+[FI_TContextMenu showContextMenuInView:atPoint:];
+[FI_TContextMenu populateTagActionsMenu:target:deleteTag:renameTag:setTagColor:];
+[FI_TContextMenu addTagColorItemsToMenu:target:setTagColor:];
+[FI_TContextMenu addFilteredQuickActions:toMenu:];

/* instance methods */
-[FI_TContextMenu initWithTitle:];
-[FI_TContextMenu initWithDelegate:];
-[FI_TContextMenu dealloc];
-[FI_TContextMenu configureFromMenuNeedsUpdate:clickedView:container:event:selectedNodes:];
-[FI_TContextMenu configureFor:browserViewController:clickedView:container:];
-[FI_TContextMenu configureForTagNode:browserViewController:clickedView:];

@end

@interface FI_TContextMenuItem : NSMenuItem {
    /* instance variables */
    B _showMeAnyway;
}

@property (TB,N,V_showMeAnyway) showMeAnyway;

/* instance methods */
-[FI_TContextMenuItem setKeyEquivalent:];
-[FI_TContextMenuItem showMeAnyway];
-[FI_TContextMenuItem setShowMeAnyway:];

@end

@interface FI_TDateFormatter : NSObject

/* class methods */
+[FI_TDateFormatter initDateFormatter];
+[FI_TDateFormatter shortDateOnly:relative:];
+[FI_TDateFormatter shortDateOnly:];
+[FI_TDateFormatter relativeShortDateOnly:];
+[FI_TDateFormatter shortDateOnlyFormatter:];
+[FI_TDateFormatter shortDateTime:relative:];
+[FI_TDateFormatter shortDateTime:];
+[FI_TDateFormatter relativeShortDateTime:];
+[FI_TDateFormatter shortDateTimeFormatter:];
+[FI_TDateFormatter mediumDateTime:relative:];
+[FI_TDateFormatter mediumDateTime:];
+[FI_TDateFormatter relativeMediumDateTime:];
+[FI_TDateFormatter mediumDateTimeFormatter:];
+[FI_TDateFormatter mediumDateOnly:relative:];
+[FI_TDateFormatter mediumDateOnly:];
+[FI_TDateFormatter relativeMediumDateOnly:];
+[FI_TDateFormatter mediumDateOnlyFormatter:];
+[FI_TDateFormatter longDateTime:relative:];
+[FI_TDateFormatter longDateTime:];
+[FI_TDateFormatter relativeLongDateTime:];
+[FI_TDateFormatter longDateTimeFormatter:];
+[FI_TDateFormatter fullDateTime:relative:];
+[FI_TDateFormatter fullDateTime:];
+[FI_TDateFormatter relativeFullDateTime:];
+[FI_TDateFormatter fullDateTimeFormatter:];
+[FI_TDateFormatter fullDateOnly:relative:];
+[FI_TDateFormatter fullDateOnly:];
+[FI_TDateFormatter relativeFullDateOnly:];
+[FI_TDateFormatter fullDateOnlyFormatter:];
+[FI_TDateFormatter timeOnly:];
+[FI_TDateFormatter timeOnlyFormatter];
+[FI_TDateFormatter fileNameTime:];
+[FI_TDateFormatter fileNameDateTime:];

@end

@interface FI_TDateFormatterController : NSObject {
    /* instance variables */
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _shortDateTimeFormatter;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _shortDateTimeFormatterRelative;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _shortDateOnlyFormatter;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _shortDateOnlyFormatterRelative;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _mediumDateTimeFormatter;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _mediumDateTimeFormatterRelative;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _mediumDateOnlyFormatter;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _mediumDateOnlyFormatterRelative;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _longDateTimeFormatter;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _longDateTimeFormatterRelative;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _fullDateTimeFormatter;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _fullDateTimeFormatterRelative;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _fullDateOnlyFormatter;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _fullDateOnlyFormatterRelative;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _timeOnlyFormatter;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _fileNameTimeFormatter;
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _fileNameDateTimeFormatter;
    {vector<TNotificationCenterObserver, std::__1::allocator<TNotificationCenterObserver> >="__begin_"^{TNotificationCenterObserver}"__end_"^{TNotificationCenterObserver}"__end_cap_"{__compressed_pair<TNotificationCenterObserver *, std::__1::allocator<TNotificationCenterObserver> >="__value_"^{TNotificationCenterObserver}}} _observers;
}

/* class methods */
+[FI_TDateFormatterController dateFormatterController];

/* instance methods */
-[FI_TDateFormatterController _init];
-[FI_TDateFormatterController shortDateOnlyFormatter:];
-[FI_TDateFormatterController shortDateTimeFormatter:];
-[FI_TDateFormatterController mediumDateTimeFormatter:];
-[FI_TDateFormatterController mediumDateOnlyFormatter:];
-[FI_TDateFormatterController longDateTimeFormatter:];
-[FI_TDateFormatterController fullDateTimeFormatter:];
-[FI_TDateFormatterController fullDateOnlyFormatter:];
-[FI_TDateFormatterController timeOnlyFormatter];
-[FI_TDateFormatterController fileNameTimeFormatter];
-[FI_TDateFormatterController fileNameDateTimeFormatter];
-[FI_TDateFormatterController reset];

@end

@interface FI_TDateTextField : FI_TTextField {
    /* instance variables */
    B _suspendReformat;
    B _autoFormatToFit;
    B _useRelativeDates;
    {TNSRef<NSDate, void>="fRef"@"NSDate"} _date;
    {TNSRef<NSDateInterval, void>="fRef"@"NSDateInterval"} _dateInterval;
    {vector<TFormattedDateEntry, std::__1::allocator<TFormattedDateEntry> >="__begin_"^{TFormattedDateEntry}"__end_"^{TFormattedDateEntry}"__end_cap_"{__compressed_pair<TFormattedDateEntry *, std::__1::allocator<TFormattedDateEntry> >="__value_"^{TFormattedDateEntry}}} _dateFormatTable;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _dateTimeFormatterChangedObserver;
}

@property (TB,N,V_suspendReformat) suspendReformat;
@property (TB,N,V_autoFormatToFit) autoFormatToFit;
@property (TB,N,V_useRelativeDates) useRelativeDates;
@property (T@"NSDate",&,D,N) date;
@property (T@"NSDateInterval",&,N) dateInterval;

/* class methods */
+[FI_TDateTextField cellClass];

/* instance methods */
-[FI_TDateTextField initCommon];
-[FI_TDateTextField awakeCommon];
-[FI_TDateTextField applySettingsFrom:];
-[FI_TDateTextField date];
-[FI_TDateTextField setDate:];
-[FI_TDateTextField dateInterval];
-[FI_TDateTextField setDateInterval:];
-[FI_TDateTextField setControlSize:];
-[FI_TDateTextField setMaxSize:];
-[FI_TDateTextField setMinSize:];
-[FI_TDateTextField setSuspendReformat:];
-[FI_TDateTextField setAutoFormatToFit:];
-[FI_TDateTextField setUseRelativeDates:];
-[FI_TDateTextField setFrameSize:];
-[FI_TDateTextField setObjectValue:];
-[FI_TDateTextField setFont:];
-[FI_TDateTextField availableTextWidth];
-[FI_TDateTextField smallestWidthForCurrentFormat];
-[FI_TDateTextField reformat];
-[FI_TDateTextField formatToFit];
-[FI_TDateTextField calcIdealSizeImpl];
-[FI_TDateTextField suspendReformat];
-[FI_TDateTextField autoFormatToFit];
-[FI_TDateTextField useRelativeDates];

@end

@interface FI_TDefaultVibrancyVisualEffectView : NSVisualEffectView

/* instance methods */
-[FI_TDefaultVibrancyVisualEffectView allowsVibrancy];

@end

@interface FI_TDesktopGridLayout : NSObject {
    /* instance variables */
    i _layoutStyle;
    B _justifiedLayout;
    {CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}} _frame;
    d _topMargin;
    d _bottomMargin;
    d _leftMargin;
    d _rightMargin;
    {CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}} _anchoredCellFrame;
    {CGSize="width"d"height"d} _cellSize;
    {TIconLayoutBitmap="fRowStride"q"fBitmap"{vector<unsigned char, std::__1::allocator<unsigned char> >="__begin_"*"__end_"*"__end_cap_"{__compressed_pair<unsigned char *, std::__1::allocator<unsigned char> >="__value_"*}}"fWidth"q"fHeight"q"fLastOpenLocation"{Location="x"q"y"q}"fStyle"i"fExpands"B} _bitmap;
}

@property (Ti,N,V_layoutStyle) layoutStyle;
@property (TB,N,V_justifiedLayout) justifiedLayout;
@property (TB,D,N) expandsIfNeeded;
@property (T{CGRect={CGPoint=dd}{CGSize=dd}},N,V_frame) frame;
@property (T{CGRect={CGPoint=dd}{CGSize=dd}},R,N) layoutFrame;
@property (Td,N,V_topMargin) topMargin;
@property (Td,N,V_bottomMargin) bottomMargin;
@property (Td,N,V_leftMargin) leftMargin;
@property (Td,N,V_rightMargin) rightMargin;
@property (T{CGSize=dd},R,N) cellSize;
@property (T{CGRect={CGPoint=dd}{CGSize=dd}},N) anchoredCellFrame;

/* instance methods */
-[FI_TDesktopGridLayout init];
-[FI_TDesktopGridLayout initWithFrame:anchoredCellFrame:layoutStyle:justifiedLayout:];
-[FI_TDesktopGridLayout initCommon];
-[FI_TDesktopGridLayout isVerticalLayout];
-[FI_TDesktopGridLayout isLTRLayout];
-[FI_TDesktopGridLayout setFrame:];
-[FI_TDesktopGridLayout layoutFrame];
-[FI_TDesktopGridLayout calculateGridDimensions];
-[FI_TDesktopGridLayout heightForRows:];
-[FI_TDesktopGridLayout getCellFrame:atGridLocation:];
-[FI_TDesktopGridLayout setAnchoredCellFrame:];
-[FI_TDesktopGridLayout anchoredCellFrame];
-[FI_TDesktopGridLayout updateGrid];
-[FI_TDesktopGridLayout setLayoutStyle:];
-[FI_TDesktopGridLayout expandsIfNeeded];
-[FI_TDesktopGridLayout setExpandsIfNeeded:];
-[FI_TDesktopGridLayout cellSize];
-[FI_TDesktopGridLayout gridDimensions];
-[FI_TDesktopGridLayout numberOfGridSpots];
-[FI_TDesktopGridLayout anchorAtGridLocation:];
-[FI_TDesktopGridLayout anchorForIndex:];
-[FI_TDesktopGridLayout nextMajorIndexFromIndex:];
-[FI_TDesktopGridLayout nearestGridLocation:];
-[FI_TDesktopGridLayout gridLocationInDirection:fromAnchor:];
-[FI_TDesktopGridLayout occupyGridSpots:];
-[FI_TDesktopGridLayout itemAtLocation:];
-[FI_TDesktopGridLayout setItemLocation:];
-[FI_TDesktopGridLayout occupyGridSpotsForRect:];
-[FI_TDesktopGridLayout clearAllItemLocations];
-[FI_TDesktopGridLayout nextOpenLocation:];
-[FI_TDesktopGridLayout layoutStyle];
-[FI_TDesktopGridLayout justifiedLayout];
-[FI_TDesktopGridLayout setJustifiedLayout:];
-[FI_TDesktopGridLayout frame];
-[FI_TDesktopGridLayout topMargin];
-[FI_TDesktopGridLayout setTopMargin:];
-[FI_TDesktopGridLayout bottomMargin];
-[FI_TDesktopGridLayout setBottomMargin:];
-[FI_TDesktopGridLayout leftMargin];
-[FI_TDesktopGridLayout setLeftMargin:];
-[FI_TDesktopGridLayout rightMargin];
-[FI_TDesktopGridLayout setRightMargin:];

@end

@interface FI_TDesktopInlinePreviewController : NSObject <QLInlinePreviewDelegate, TTrackingAreaOwnerProtocol> {
    /* instance variables */
    {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} _lock;
    {TNSWeakPtr<NSObject<TDesktopInlinePreviewDataSource>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDataSource;
    {TNSRef<QLInlinePreviewController, void>="fRef"@"QLInlinePreviewController"} _rolloverInlinePreviewController;
    {TNSRef<QLInlinePreviewController, void>="fRef"@"QLInlinePreviewController"} _playInlinePreviewController;
    {TNSRef<QLInlinePreviewController, void>="fRef"@"QLInlinePreviewController"} _mouseInlinePreviewController;
}

@property (T@"NSObject<TDesktopInlinePreviewDataSource>",W,N) dataSource;
@property (T@"QLPreviewView",R,&,D,N) sharedPreviewView;
@property (TB,D,N) inlinePreviewEnabled;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TDesktopInlinePreviewController initWithDataSource:];
-[FI_TDesktopInlinePreviewController dealloc];
-[FI_TDesktopInlinePreviewController dataSource];
-[FI_TDesktopInlinePreviewController setDataSource:];
-[FI_TDesktopInlinePreviewController sharedPreviewView];
-[FI_TDesktopInlinePreviewController _startInlinePreview];
-[FI_TDesktopInlinePreviewController _stopInlinePreview];
-[FI_TDesktopInlinePreviewController inlinePreviewEnabled];
-[FI_TDesktopInlinePreviewController _inlinePreviewEnabledWhileLocked];
-[FI_TDesktopInlinePreviewController setInlinePreviewEnabled:];
-[FI_TDesktopInlinePreviewController stopInlinePreviewForItem:];
-[FI_TDesktopInlinePreviewController selectionDidChange:];
-[FI_TDesktopInlinePreviewController _allowInlinePreviewForItem:];
-[FI_TDesktopInlinePreviewController _inlinePreviewModeForItem:outIconFlavor:];
-[FI_TDesktopInlinePreviewController _inlinePreviewControllerOfItem:];
-[FI_TDesktopInlinePreviewController _swapInlinePreviewControllers];
-[FI_TDesktopInlinePreviewController _itemForEvent:];
-[FI_TDesktopInlinePreviewController _hostingViewForEvent:];
-[FI_TDesktopInlinePreviewController mouseEntered:];
-[FI_TDesktopInlinePreviewController mouseExited:];
-[FI_TDesktopInlinePreviewController mouseDown:];
-[FI_TDesktopInlinePreviewController inlinePreview:frameForPreviewItem:];
-[FI_TDesktopInlinePreviewController inlinePreview:contentFrameForPreviewItem:];
-[FI_TDesktopInlinePreviewController inlinePreview:rolloverFrameForPreviewItem:];
-[FI_TDesktopInlinePreviewController inlinePreview:willLoadPreviewItem:];
-[FI_TDesktopInlinePreviewController inlinePreview:expectedModeForPreviewItem:flavor:];
-[FI_TDesktopInlinePreviewController inlinePreview:didChangeToState:];

@end

@interface FI_TDesktopInlineProgressView : FI_TUpdateLayerView <TTrackingAreaOwnerProtocol, CAAnimationDelegate, CALayerDelegate> {
    /* instance variables */
    {TNSRef<FI_TInlineProgressHostLayer, void>="fRef"@"FI_TInlineProgressHostLayer"} _inlineProgressHostLayer;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _cancelButtonHandler;
}

@property (Td,D,N) percentComplete;
@property (TI,D,N) state;
@property (TB,D,N) canCancel;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TDesktopInlineProgressView initWithFrame:canCancel:initialPercentComplete:];
-[FI_TDesktopInlineProgressView dealloc];
-[FI_TDesktopInlineProgressView initCommon];
-[FI_TDesktopInlineProgressView percentComplete];
-[FI_TDesktopInlineProgressView setPercentComplete:];
-[FI_TDesktopInlineProgressView setPercentCompleteWithoutAnimation:];
-[FI_TDesktopInlineProgressView state];
-[FI_TDesktopInlineProgressView setState:];
-[FI_TDesktopInlineProgressView canCancel];
-[FI_TDesktopInlineProgressView setCanCancel:];
-[FI_TDesktopInlineProgressView baselineOffset];
-[FI_TDesktopInlineProgressView iconFrame];
-[FI_TDesktopInlineProgressView setIconFrame:baselineOffset:];
-[FI_TDesktopInlineProgressView setCancelButtonHandler:];
-[FI_TDesktopInlineProgressView completeAnimation];
-[FI_TDesktopInlineProgressView layer:shouldInheritContentsScale:fromWindow:];
-[FI_TDesktopInlineProgressView hitTest:];
-[FI_TDesktopInlineProgressView mouseDown:];
-[FI_TDesktopInlineProgressView mouseUp:];
-[FI_TDesktopInlineProgressView mouseEntered:];
-[FI_TDesktopInlineProgressView mouseExited:];
-[FI_TDesktopInlineProgressView acceptsFirstMouse:];
-[FI_TDesktopInlineProgressView acceptsFirstResponder];
-[FI_TDesktopInlineProgressView startTrackingCancelButton];
-[FI_TDesktopInlineProgressView stopTrackingCancelButton];
-[FI_TDesktopInlineProgressView updateTrackingAreas];
-[FI_TDesktopInlineProgressView animationDidStop:finished:];
-[FI_TDesktopInlineProgressView accessibilityIsIgnored];

@end

@interface FI_TDesktopTitleBubbleView : FI_TDrawRectView <TImageAttachmentContainer> {
    /* instance variables */
    {TDesktopTitleMetrics="fTextStorage"{TNSRef<NSTextStorage, void>="fRef"@"NSTextStorage"}"fLayoutManager"{TNSRef<FI_TDesktopTitleLayoutManager, void>="fRef"@"FI_TDesktopTitleLayoutManager"}"fTextContainer"{TNSRef<NSTextContainer, void>="fRef"@"NSTextContainer"}"fTruncatedLayoutManager"{TNSRef<FI_TDesktopTitleLayoutManager, void>="fRef"@"FI_TDesktopTitleLayoutManager"}"fTruncatedTextStorage"{TNSRef<NSTextStorage, void>="fRef"@"NSTextStorage"}"fTruncatedTextContainer"{TNSRef<NSTextContainer, void>="fRef"@"NSTextContainer"}"fMaxLines"Q"fMaxTextWidth"d"fUsedTextFrame"{CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}}"fAvailableTextFrame"{CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}}"fIdealTextFrame"{CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}}"fLineFrames"{vector<CGRect, std::__1::allocator<CGRect> >="__begin_"^{CGRect}"__end_"^{CGRect}"__end_cap_"{__compressed_pair<CGRect *, std::__1::allocator<CGRect> >="__value_"^{CGRect}}}"fLineGlyphRanges"{vector<_NSRange, std::__1::allocator<_NSRange> >="__begin_"^{_NSRange}"__end_"^{_NSRange}"__end_cap_"{__compressed_pair<_NSRange *, std::__1::allocator<_NSRange> >="__value_"^{_NSRange}}}"fLineCharRanges"{vector<_NSRange, std::__1::allocator<_NSRange> >="__begin_"^{_NSRange}"__end_"^{_NSRange}"__end_cap_"{__compressed_pair<_NSRange *, std::__1::allocator<_NSRange> >="__value_"^{_NSRange}}}"fCenteredHorizontalInset"d"fAlignedHorizontalInset"d"fIsTruncatingLastLine"B"fNeedsCalculation"B} _textMetrics;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _toolTip;
    {CGSize="width"d"height"d} _idealSize;
    B _isSelected;
    B _isDragItem;
    B _useActiveAppearance;
    B _useDesktopSelectionColor;
    B _useAutoLayoutInPreviewPane;
    B _includeShadowPadding;
    B _drawAntiAliased;
    B _isOverlappingTitle;
    {TNSRef<NSColor, void>="fRef"@"NSColor"} _superViewsBackgroundColor;
    {vector<int, std::__1::allocator<int> >="__begin_"^i"__end_"^i"__end_cap_"{__compressed_pair<int *, std::__1::allocator<int> >="__value_"^i}} _tagColorIndexes;
    {TNSRef<FI_TICloudBadgePlaceholderView, void>="fRef"@"FI_TICloudBadgePlaceholderView"} _iCloudBadgeView;
    {TNSRef<FI_TUpdateLayerView, void>="fRef"@"FI_TUpdateLayerView"} _imageAttachmentPlaceholder;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _imageAttachment;
    B _isDimmed;
}

@property (T@"NSAttributedString",&,D) attrString;
@property (TQ) maxLines;
@property (TB,D,GisSelected) selected;
@property (TB,D,GisDragItem) dragItem;
@property (TB,D,GisOverlappingTitle) overlappingTitle;
@property (TB,D) useActiveAppearance;
@property (TB,V_useDesktopSelectionColor) useDesktopSelectionColor;
@property (TB,D) includeShadowPadding;
@property (TB,V_drawAntiAliased) drawAntiAliased;
@property (T@"NSColor",D) superViewsBackgroundColor;
@property (TB,D,GisDimmed) dimmed;
@property (TB,N,V_useAutoLayoutInPreviewPane) useAutoLayoutInPreviewPane;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TDesktopTitleBubbleView desktopAppearanceSelectionColor:];
+[FI_TDesktopTitleBubbleView iconViewAppearanceSelectionColor:];

/* instance methods */
-[FI_TDesktopTitleBubbleView initCommon];
-[FI_TDesktopTitleBubbleView dealloc];
-[FI_TDesktopTitleBubbleView _windowChangedKeyState];
-[FI_TDesktopTitleBubbleView _isActive];
-[FI_TDesktopTitleBubbleView placeholderImageAttachmentFrameAt:finalExtraSizer:];
-[FI_TDesktopTitleBubbleView layout];
-[FI_TDesktopTitleBubbleView selectionColor:];
-[FI_TDesktopTitleBubbleView drawRect:];
-[FI_TDesktopTitleBubbleView linesToDrawNotTruncated];
-[FI_TDesktopTitleBubbleView desktopWindowMainStateChanged];
-[FI_TDesktopTitleBubbleView attrString];
-[FI_TDesktopTitleBubbleView setAttrString:];
-[FI_TDesktopTitleBubbleView setMinSize:];
-[FI_TDesktopTitleBubbleView setMaxSize:];
-[FI_TDesktopTitleBubbleView setFrameOrBoundsSizeHelper:oldSize:sizeChangerFunc:];
-[FI_TDesktopTitleBubbleView _superSetFrameSize:];
-[FI_TDesktopTitleBubbleView setFrameSize:];
-[FI_TDesktopTitleBubbleView _superSetBoundsSize:];
-[FI_TDesktopTitleBubbleView setBoundsSize:];
-[FI_TDesktopTitleBubbleView titleFrame];
-[FI_TDesktopTitleBubbleView bubbleFrame];
-[FI_TDesktopTitleBubbleView idealSize];
-[FI_TDesktopTitleBubbleView invalidateIdealSize];
-[FI_TDesktopTitleBubbleView maxLines];
-[FI_TDesktopTitleBubbleView setMaxLines:];
-[FI_TDesktopTitleBubbleView isSelected];
-[FI_TDesktopTitleBubbleView setSelected:];
-[FI_TDesktopTitleBubbleView setTagColorIndexes:];
-[FI_TDesktopTitleBubbleView isDragItem];
-[FI_TDesktopTitleBubbleView setDragItem:];
-[FI_TDesktopTitleBubbleView useActiveAppearance];
-[FI_TDesktopTitleBubbleView setUseActiveAppearance:];
-[FI_TDesktopTitleBubbleView isOverlappingTitle];
-[FI_TDesktopTitleBubbleView setOverlappingTitle:];
-[FI_TDesktopTitleBubbleView includeShadowPadding];
-[FI_TDesktopTitleBubbleView setIncludeShadowPadding:];
-[FI_TDesktopTitleBubbleView superViewsBackgroundColor];
-[FI_TDesktopTitleBubbleView setSuperViewsBackgroundColor:];
-[FI_TDesktopTitleBubbleView isDimmed];
-[FI_TDesktopTitleBubbleView setDimmed:];
-[FI_TDesktopTitleBubbleView showBubble];
-[FI_TDesktopTitleBubbleView mouseDown:];
-[FI_TDesktopTitleBubbleView mouseUp:];
-[FI_TDesktopTitleBubbleView mouseDragged:];
-[FI_TDesktopTitleBubbleView isICloudBadgeVisible];
-[FI_TDesktopTitleBubbleView setICloudBadgeClickHandler:context:forBadge:];
-[FI_TDesktopTitleBubbleView removeICloudBadgeView];
-[FI_TDesktopTitleBubbleView hasImageAttachment];
-[FI_TDesktopTitleBubbleView setImageAttachment:toolTip:];
-[FI_TDesktopTitleBubbleView hitTest:];
-[FI_TDesktopTitleBubbleView intersectsRect:];
-[FI_TDesktopTitleBubbleView lineBubbleFrames];
-[FI_TDesktopTitleBubbleView acceptsFirstMouse:];
-[FI_TDesktopTitleBubbleView updateTrackingAreas];
-[FI_TDesktopTitleBubbleView toolTip];
-[FI_TDesktopTitleBubbleView setToolTip:];
-[FI_TDesktopTitleBubbleView view:stringForToolTip:point:userData:];
-[FI_TDesktopTitleBubbleView iCloudBadgePlaceholderView];
-[FI_TDesktopTitleBubbleView intrinsicContentSize];
-[FI_TDesktopTitleBubbleView invalidateIntrinsicContentSize];
-[FI_TDesktopTitleBubbleView setICloudBadge:keepPlaceHolder:placeHolder:clickHandler:context:];
-[FI_TDesktopTitleBubbleView drawAntiAliased];
-[FI_TDesktopTitleBubbleView setDrawAntiAliased:];
-[FI_TDesktopTitleBubbleView useAutoLayoutInPreviewPane];
-[FI_TDesktopTitleBubbleView setUseAutoLayoutInPreviewPane:];
-[FI_TDesktopTitleBubbleView useDesktopSelectionColor];
-[FI_TDesktopTitleBubbleView setUseDesktopSelectionColor:];

@end

@interface FI_TDesktopTitleLayoutManager : NSLayoutManager

/* instance methods */
-[FI_TDesktopTitleLayoutManager showCGGlyphs:positions:count:font:textMatrix:attributes:inContext:];
-[FI_TDesktopTitleLayoutManager attachmentFrameAtGlyphIndex:relativeToLineFragment:];
-[FI_TDesktopTitleLayoutManager attachmentFrameAtCharacterIndex:];
-[FI_TDesktopTitleLayoutManager attachmentFrameAtCharacterIndex:relativeToLineFragment:];
-[FI_TDesktopTitleLayoutManager attachmentFrameAtCharacterIndex:relativeToLineFragment:inFrame:];

@end

@interface FI_TDiscardSmartFolderSheetClient : NSObject <TStdAlertSheetClientProtocol> {
    /* instance variables */
    {TNSWeakPtr<FI_TBrowserContainerController, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakContainerController;
}

@property (T@"FI_TBrowserContainerController",R,W,D) containerController;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TDiscardSmartFolderSheetClient clientWithContainerController:];

/* instance methods */
-[FI_TDiscardSmartFolderSheetClient containerController];
-[FI_TDiscardSmartFolderSheetClient setContainerController:];
-[FI_TDiscardSmartFolderSheetClient stdAlertSheetOKButtonPressed];
-[FI_TDiscardSmartFolderSheetClient stdAlertSheetCancelButtonPressed];
-[FI_TDiscardSmartFolderSheetClient stdAlertSheetOtherButtonPressed];

@end

@interface FI_TDragAndDrop : NSObject

/* class methods */
+[FI_TDragAndDrop isDropInProgress];
+[FI_TDragAndDrop currentDropOperation];
+[FI_TDragAndDrop beginDropWithDraggingInfo:];
+[FI_TDragAndDrop updateDropOnTarget:altTarget:withDraggingInfo:outDropTargetAcceptsDrop:];
+[FI_TDragAndDrop updateDropOnNode:withDraggingInfo:actionsAllowed:showDisallowedCursor:];
+[FI_TDragAndDrop endDrop];
+[FI_TDragAndDrop isDragOverMenuBar:];

@end

@interface FI_TDrawRectView : FI_TView

@property (T@"NSColor",&,D,N) backgroundColor;

/* instance methods */
-[FI_TDrawRectView drawRect:];

@end

@interface FI_TEditTextField : FI_TTextField {
    /* instance variables */
    Q _maxChars;
}

@property (TQ,N,V_maxChars) maxChars;

/* instance methods */
-[FI_TEditTextField initWithCoder:];
-[FI_TEditTextField initWithFrame:];
-[FI_TEditTextField initCommon];
-[FI_TEditTextField applySettingsFrom:];
-[FI_TEditTextField setMaxChars:];
-[FI_TEditTextField textView:shouldChangeTextInRange:replacementString:];
-[FI_TEditTextField maxChars];

@end

@interface FI_TEjectButtonCell : FI_IActionButtonCell

/* instance methods */
-[FI_TEjectButtonCell initCommon];
-[FI_TEjectButtonCell imageForActionButtonState:];

@end

@interface FI_TFENodePBWriterForDrag : FI_TFENodePasteboardItem {
    /* instance variables */
    {CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}} _globalBounds;
    {vector<TTypedData, std::__1::allocator<TTypedData> >="__begin_"^{TTypedData}"__end_"^{TTypedData}"__end_cap_"{__compressed_pair<TTypedData *, std::__1::allocator<TTypedData> >="__value_"^{TTypedData}}} _clippingData;
    B _isSidebarItem;
    q _windowNumber;
}

@property (TB,N,V_isSidebarItem) isSidebarItem;
@property (T{CGRect={CGPoint=dd}{CGSize=dd}},N,V_globalBounds) globalBounds;
@property (T{vector<TTypedData, std::__1::allocator<TTypedData> >=^{TTypedData}^{TTypedData}{__compressed_pair<TTypedData *, std::__1::allocator<TTypedData> >=^{TTypedData}}},N,V_clippingData) clippingData;
@property (Tq,N,V_windowNumber) windowNumber;

/* instance methods */
-[FI_TFENodePBWriterForDrag typesForClippings];
-[FI_TFENodePBWriterForDrag writableTypesForPasteboard:];
-[FI_TFENodePBWriterForDrag pasteboardPropertyListForType:];
-[FI_TFENodePBWriterForDrag globalBounds];
-[FI_TFENodePBWriterForDrag setGlobalBounds:];
-[FI_TFENodePBWriterForDrag clippingData];
-[FI_TFENodePBWriterForDrag setClippingData:];
-[FI_TFENodePBWriterForDrag isSidebarItem];
-[FI_TFENodePBWriterForDrag setIsSidebarItem:];
-[FI_TFENodePBWriterForDrag windowNumber];
-[FI_TFENodePBWriterForDrag setWindowNumber:];

@end

@interface FI_TFENodePasteboardItem : NSObject <NSPasteboardReading, NSPasteboardWriting> {
    /* instance variables */
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _node;
}

@property (Tr^{TFENode=^{OpaqueNodeRef}},R,N,V_node) node;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TFENodePasteboardItem readableTypesForPasteboard:];
+[FI_TFENodePasteboardItem readingOptionsForType:pasteboard:];

/* instance methods */
-[FI_TFENodePasteboardItem initWithNode:];
-[FI_TFENodePasteboardItem initWithPasteboardPropertyList:ofType:];
-[FI_TFENodePasteboardItem copyURLForType:];
-[FI_TFENodePasteboardItem writableTypesForPasteboard:];
-[FI_TFENodePasteboardItem writingOptionsForType:pasteboard:];
-[FI_TFENodePasteboardItem pasteboardPropertyListForType:];
-[FI_TFENodePasteboardItem node];

@end

@interface FI_TFakeTagsMenuItemView : FI_TUpdateLayerView {
    /* instance variables */
    B _selected;
    {TNSRef<NSView, void>="fRef"@"NSView"} _selectionView;
    {TNSRef<FI_TTextField, void>="fRef"@"FI_TTextField"} _titleField;
}

@property (TB,N,V_selected) selected;

/* class methods */
+[FI_TFakeTagsMenuItemView fakeMenuItemViewWithFrame:];

/* instance methods */
-[FI_TFakeTagsMenuItemView initCommon];
-[FI_TFakeTagsMenuItemView layout];
-[FI_TFakeTagsMenuItemView setSelected:];
-[FI_TFakeTagsMenuItemView mouseDown:];
-[FI_TFakeTagsMenuItemView mouseUp:];
-[FI_TFakeTagsMenuItemView mouseEntered:];
-[FI_TFakeTagsMenuItemView mouseExited:];
-[FI_TFakeTagsMenuItemView selected];

@end

@interface FI_TFileSizeAsKBFormatter : FI_TFileSizeFormatter {
    /* instance variables */
    {TNSRef<FI_TFileSizeFormatter, void>="fRef"@"FI_TFileSizeFormatter"} _fileSizeFormatterZeroValue;
}

/* class methods */
+[FI_TFileSizeAsKBFormatter sharedFormatter];

/* instance methods */
-[FI_TFileSizeAsKBFormatter initCommon];
-[FI_TFileSizeAsKBFormatter setStableWidth:];
-[FI_TFileSizeAsKBFormatter stringForObjectValue:];

@end

@interface FI_TFileSizeFormatter : NSNumberFormatter {
    /* instance variables */
    @"NSString" _invalidSizeStr;
    Q _options;
}

@property (T@"NSString",&,V_invalidSizeStr) invalidSizeStr;
@property (TB,D) stableWidth;
@property (TB,D) sizeInBytes;
@property (TB,D) specialZeroHandling;

/* class methods */
+[FI_TFileSizeFormatter fileSizeFormatter];

/* instance methods */
-[FI_TFileSizeFormatter init];
-[FI_TFileSizeFormatter initWithCoder:];
-[FI_TFileSizeFormatter initCommon];
-[FI_TFileSizeFormatter dealloc];
-[FI_TFileSizeFormatter setStableWidth:];
-[FI_TFileSizeFormatter setSizeInBytes:];
-[FI_TFileSizeFormatter setSpecialZeroHandling:];
-[FI_TFileSizeFormatter stringForObjectValue:];
-[FI_TFileSizeFormatter numberFromString:];
-[FI_TFileSizeFormatter invalidSizeStr];
-[FI_TFileSizeFormatter setInvalidSizeStr:];

@end

@interface FI_TFileSystemOperation : FI_IAsyncNodeOperation

@property (T@"NSObject<TFileSystemOperationDelegateProtocol>",W,N) delegate;

/* class methods */
+[FI_TFileSystemOperation operationWithNodes:delegate:];

/* instance methods */
-[FI_TFileSystemOperation initWithNodes:delegate:];
-[FI_TFileSystemOperation initWithNodes:];
-[FI_TFileSystemOperation makeDelegate];
-[FI_TFileSystemOperation delegate];
-[FI_TFileSystemOperation setDelegate:];
-[FI_TFileSystemOperation configureOperationRecord:forNode:];
-[FI_TFileSystemOperation startSuboperation:string:propertyList:];
-[FI_TFileSystemOperation startSuboperation:string:propertyList:target:];
-[FI_TFileSystemOperation cancelOperation];
-[FI_TFileSystemOperation uniqueNameProc:seedFileSuffix:reservedName:];

@end

@interface FI_TFileSystemOperationDelegate : NSObject <TFileSystemOperationDelegateProtocol> {
    /* instance variables */
    B tornDown;
    @"FI_TFileSystemOperationDelegate" _selfReference;
}

@property (T@"FI_TFileSystemOperationDelegate",&,N,V_selfReference) selfReference;
@property (TB,GisTornDown,VtornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TFileSystemOperationDelegate makeDelegate];

/* instance methods */
-[FI_TFileSystemOperationDelegate initPriv];
-[FI_TFileSystemOperationDelegate asyncNodeOperation:errorNotification:error:reply:];
-[FI_TFileSystemOperationDelegate asyncNodeOperation:completedNotification:];
-[FI_TFileSystemOperationDelegate aboutToTearDown];
-[FI_TFileSystemOperationDelegate selfReference];
-[FI_TFileSystemOperationDelegate setSelfReference:];
-[FI_TFileSystemOperationDelegate isTornDown];
-[FI_TFileSystemOperationDelegate setTornDown:];

@end

@interface FI_TFloatingInputView : NSTextView

/* instance methods */
-[FI_TFloatingInputView validAttributesForMarkedText];

@end

@interface FI_TFloatingInputWindow : NSPanel {
    /* instance variables */
    {TNSRef<FI_TFloatingInputView, void>="fRef"@"FI_TFloatingInputView"} _floatingInputView;
}

/* instance methods */
-[FI_TFloatingInputWindow init];
-[FI_TFloatingInputWindow preProcessedByInputMethod:forDelegate:];
-[FI_TFloatingInputWindow setText:];
-[FI_TFloatingInputWindow text];
-[FI_TFloatingInputWindow inputContext];
-[FI_TFloatingInputWindow canBecomeKeyWindow];
-[FI_TFloatingInputWindow canBecomeMainWindow];

@end

@interface FI_TFloatingInputWindowController : NSWindowController <NSWindowDelegate> {
    /* instance variables */
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _keyboardInputSourceChangedObserver;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TFloatingInputWindowController singleton];

/* instance methods */
-[FI_TFloatingInputWindowController _initWithWindow:];
-[FI_TFloatingInputWindowController dealloc];
-[FI_TFloatingInputWindowController preProcessedByInputMethod:forDelegate:];
-[FI_TFloatingInputWindowController inputContext];
-[FI_TFloatingInputWindowController windowWillClose:];

@end

@interface FI_TGenericPropertyValueApplicatorStub : FI_IPropertyValueApplicator {
    /* instance variables */
    {function<int (NSObject *, const TFENodeVector &)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<int (NSObject *, const TFENodeVector &)>}} _valueApplicator;
    {function<bool (const TFENodeVector &)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<bool (const TFENodeVector &)>}} _canModifyGetter;
}

@property (T{function<int (NSObject *, const TFENodeVector &)>={type=[32C]}^{__base<int (NSObject *, const TFENodeVector &)>}},N,V_valueApplicator) valueApplicator;
@property (T{function<bool (const TFENodeVector &)>={type=[32C]}^{__base<bool (const TFENodeVector &)>}},N,V_canModifyGetter) canModifyGetter;

/* instance methods */
-[FI_TGenericPropertyValueApplicatorStub applyValue:toNodes:];
-[FI_TGenericPropertyValueApplicatorStub canModifyNodes:];
-[FI_TGenericPropertyValueApplicatorStub valueApplicator];
-[FI_TGenericPropertyValueApplicatorStub setValueApplicator:];
-[FI_TGenericPropertyValueApplicatorStub canModifyGetter];
-[FI_TGenericPropertyValueApplicatorStub setCanModifyGetter:];

@end

@interface FI_TGenericPropertyValueExtractorStub : FI_IPropertyValueExtractor {
    /* instance variables */
    {function<NSObject *(const TFENodeVector &)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<NSObject *(const TFENodeVector &)>}} _valueExtractor;
    {function<bool (unsigned int)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<bool (unsigned int)>}} _needsUpdateGetter;
    {function<bool (const TFENodeVector &)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<bool (const TFENodeVector &)>}} _isApplicableGetter;
}

@property (T{function<NSObject *(const TFENodeVector &)>={type=[32C]}^{__base<NSObject *(const TFENodeVector &)>}},N,V_valueExtractor) valueExtractor;
@property (T{function<bool (unsigned int)>={type=[32C]}^{__base<bool (unsigned int)>}},N,V_needsUpdateGetter) needsUpdateGetter;
@property (T{function<bool (const TFENodeVector &)>={type=[32C]}^{__base<bool (const TFENodeVector &)>}},N,V_isApplicableGetter) isApplicableGetter;

/* instance methods */
-[FI_TGenericPropertyValueExtractorStub extractValueFromNodes:];
-[FI_TGenericPropertyValueExtractorStub needsUpdateForProperty:];
-[FI_TGenericPropertyValueExtractorStub isApplicableToNodes:];
-[FI_TGenericPropertyValueExtractorStub valueExtractor];
-[FI_TGenericPropertyValueExtractorStub setValueExtractor:];
-[FI_TGenericPropertyValueExtractorStub needsUpdateGetter];
-[FI_TGenericPropertyValueExtractorStub setNeedsUpdateGetter:];
-[FI_TGenericPropertyValueExtractorStub isApplicableGetter];
-[FI_TGenericPropertyValueExtractorStub setIsApplicableGetter:];

@end

@interface FI_TGoToAutoCompletionController : NSObject <NSCopying> {
    /* instance variables */
    {TSpinLock="fSpinLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}} _lock;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _pathToCompleteStr;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _adjustedPathToCompleteStr;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _nodesInPath;
    B _adjustedPathToCompleteIsValid;
    B _isAutoCompleting;
    B _isQuit;
    {vector<TCompletionNodeAndNames, std::__1::allocator<TCompletionNodeAndNames> >="__begin_"^{TCompletionNodeAndNames}"__end_"^{TCompletionNodeAndNames}"__end_cap_"{__compressed_pair<TCompletionNodeAndNames *, std::__1::allocator<TCompletionNodeAndNames> >="__value_"^{TCompletionNodeAndNames}}} _completionNodesAndNames;
    {vector<TCompletionNodeAndNames, std::__1::allocator<TCompletionNodeAndNames> >="__begin_"^{TCompletionNodeAndNames}"__end_"^{TCompletionNodeAndNames}"__end_cap_"{__compressed_pair<TCompletionNodeAndNames *, std::__1::allocator<TCompletionNodeAndNames> >="__value_"^{TCompletionNodeAndNames}}} _filteredSortedCompletionNodesAndNames;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _updatePathHandler;
    {function<TString (const TString &)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<TString (const TString &)>}} _autoCompleteHandler;
    {function<void (const TFENode &, const TString &)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void (const TFENode &, const TString &)>}} _completionHandler;
}

@property (T{TString={TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >=^{__CFString}}},R,D,N) pathToCompleteStr;
@property (T{TString={TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >=^{__CFString}}},R,D,N) adjustedPathToCompleteStr;
@property (TB,R,D,N) adjustedPathToCompleteIsValid;
@property (TB,R,D,N) isAutoCompleting;
@property (TB,R,D,N) isQuit;

/* class methods */
+[FI_TGoToAutoCompletionController _filterCompletionNodesAndNames:withPartialWord:];

/* instance methods */
-[FI_TGoToAutoCompletionController dealloc];
-[FI_TGoToAutoCompletionController copyWithZone:];
-[FI_TGoToAutoCompletionController pathToCompleteStr];
-[FI_TGoToAutoCompletionController _pathToCompleteStr];
-[FI_TGoToAutoCompletionController _setPathToCompleteStr:];
-[FI_TGoToAutoCompletionController adjustedPathToCompleteStr];
-[FI_TGoToAutoCompletionController _adjustedPathToCompleteStr];
-[FI_TGoToAutoCompletionController _setAdjustedPathToCompleteStr:];
-[FI_TGoToAutoCompletionController adjustedPathToCompleteIsValid];
-[FI_TGoToAutoCompletionController _adjustedPathToCompleteIsValid];
-[FI_TGoToAutoCompletionController _setAdjustedPathToCompleteIsValid:];
-[FI_TGoToAutoCompletionController nodesInPath];
-[FI_TGoToAutoCompletionController _nodesInPath];
-[FI_TGoToAutoCompletionController _setNodesInPath:];
-[FI_TGoToAutoCompletionController completionNodesAndNames];
-[FI_TGoToAutoCompletionController _completionNodesAndNames];
-[FI_TGoToAutoCompletionController _setCompletionNodesAndNames:];
-[FI_TGoToAutoCompletionController filteredSortedCompletionNodesAndNames];
-[FI_TGoToAutoCompletionController _filteredSortedCompletionNodesAndNames];
-[FI_TGoToAutoCompletionController _setFilteredSortedCompletionNodesAndNames:];
-[FI_TGoToAutoCompletionController isAutoCompleting];
-[FI_TGoToAutoCompletionController _isAutoCompleting];
-[FI_TGoToAutoCompletionController setIsAutoCompleting:];
-[FI_TGoToAutoCompletionController _setIsAutoCompleting:];
-[FI_TGoToAutoCompletionController isQuit];
-[FI_TGoToAutoCompletionController _isQuit];
-[FI_TGoToAutoCompletionController _setQuit:];
-[FI_TGoToAutoCompletionController quit];
-[FI_TGoToAutoCompletionController autoCompletePath:relativeToNode:allowLeftoverLastPathComponent:updatePathHandler:autoCompleteHandler:completionHandler:];
-[FI_TGoToAutoCompletionController completionNamesForPartialWord:];
-[FI_TGoToAutoCompletionController canReuseControllerWithPath:];
-[FI_TGoToAutoCompletionController _canReuseControllerWithPath:];

@end

@interface FI_TGoToFieldEditor : NSTextView

/* instance methods */
-[FI_TGoToFieldEditor initWithFrame:textContainer:];
-[FI_TGoToFieldEditor initWithCoder:];
-[FI_TGoToFieldEditor rangeForUserCompletion];
-[FI_TGoToFieldEditor doCommandBySelector:];

@end

@interface FI_TGotoWindowController : FI_TScriptableWindowController <NSComboBoxDelegate, NSComboBoxDataSource, NSWindowDelegate> {
    /* instance variables */
    @"NSComboBox" _pathComboBox;
    @"FI_TProgressIndicator" _progress;
    @"NSString" _errorMsgText;
    B _isGoingToFolder;
    B _isAutoCompleting;
    B _isAutoCompleteUIVisible;
    B _changingStringOrSelection;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _relativeToNode;
    {TGoToPathToAutoCompleteHelper="fUIPathPrefix"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fAutoCompletePathPrefix"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _autoCompleteHelper;
    {TriStateBool="fState"i} _isTabAutoCompleting;
    {TNSRef<FI_TGoToAutoCompletionController, void>="fRef"@"FI_TGoToAutoCompletionController"} _autoCompletionController;
    {TNSRef<FI_TGoToFieldEditor, void>="fRef"@"FI_TGoToFieldEditor"} _fieldEditor;
    {TNSWeakPtr<NSObject<TGoToWindowDelegate>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
    {TNSWeakPtr<NSWindow, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakParentWindow;
    B _allowLeftoverLastPathComponent;
    B _selectionChangedDuringAutoCompletion;
    {function<void (FI_TGotoWindowController *, const TFENode &, const TFENode &, const TString &)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void (FI_TGotoWindowController *, const TFENode &, const TFENode &, const TString &)>}} _completionHandler;
    {TNSWeakPtr<FI_TRunAfterHelper, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _autoCompleteNowToken;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _textDidChangeObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _didChangeSelectionObserver;
    {TNSRef<NSTouchBar, void>="fRef"@"NSTouchBar"} _goAndCancelButtonsTouchBar;
    {TNSRef<NSCustomTouchBarItem, void>="fRef"@"NSCustomTouchBarItem"} _goAndCancelButtonsTouchBarItem;
}

@property (T@"NSString",&,N,V_errorMsgText) errorMsgText;
@property (TB,N,V_isGoingToFolder) isGoingToFolder;
@property (TB,N,V_isAutoCompleting) isAutoCompleting;
@property (TB,N,V_isAutoCompleteUIVisible) isAutoCompleteUIVisible;
@property (TB,R,D,N) enableGoBtn;
@property (TB,R,D,N) enablePathComboBox;
@property (TB,R,D,N) showProgress;
@property (T@"NSWindow",R,W,D,N) parentWindow;
@property (T@"NSObject<TGoToWindowDelegate>",W,D,N) delegate;
@property (TB,N,V_allowLeftoverLastPathComponent) allowLeftoverLastPathComponent;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TGotoWindowController showGoToWindowRelativeToNode:parentWindow:initialPath:allowLeftoverLastPathComponent:completionHandler:];
+[FI_TGotoWindowController keyPathsForValuesAffectingEnableGoBtn];
+[FI_TGotoWindowController keyPathsForValuesAffectingEnablePathComboBox];
+[FI_TGotoWindowController keyPathsForValuesAffectingShowProgress];
+[FI_TGotoWindowController calcPathToAutoComplete:relativeToNode:delegate:];

/* instance methods */
-[FI_TGotoWindowController _initWithRelativeToNode:parentWindow:initialPath:allowLeftoverLastPathComponent:completionHandler:];
-[FI_TGotoWindowController parentWindow];
-[FI_TGotoWindowController setParentWindow:];
-[FI_TGotoWindowController delegate];
-[FI_TGotoWindowController setDelegate:];
-[FI_TGotoWindowController windowDidLoad];
-[FI_TGotoWindowController windowWillClose:];
-[FI_TGotoWindowController enableGoBtn];
-[FI_TGotoWindowController updateEnableGoBtn];
-[FI_TGotoWindowController enablePathComboBox];
-[FI_TGotoWindowController showProgress];
-[FI_TGotoWindowController setCompletionHandler:];
-[FI_TGotoWindowController aboutToTearDown];
-[FI_TGotoWindowController control:textView:doCommandBySelector:];
-[FI_TGotoWindowController windowWillReturnFieldEditor:toObject:];
-[FI_TGotoWindowController uiPath];
-[FI_TGotoWindowController moveSelectionTo:];
-[FI_TGotoWindowController moveSelectionToEnd];
-[FI_TGotoWindowController autoCompleteSoon];
-[FI_TGotoWindowController autoCompleteNow];
-[FI_TGotoWindowController autoCompleteNowAndValidate:];
-[FI_TGotoWindowController updatePathHandler];
-[FI_TGotoWindowController updateOrigAutoCompletePath:withAdjustedAutoCompletePath:adjustedPathIsValid:];
-[FI_TGotoWindowController autoCompleteHandler:];
-[FI_TGotoWindowController autoCompleteWithSingleCompletionName:];
-[FI_TGotoWindowController completionHandler:leftoverLastPathComponent:];
-[FI_TGotoWindowController go:];
-[FI_TGotoWindowController cancel:];
-[FI_TGotoWindowController control:textView:completions:forPartialWordRange:indexOfSelectedItem:];
-[FI_TGotoWindowController numberOfItemsInComboBox:];
-[FI_TGotoWindowController comboBox:objectValueForItemAtIndex:];
-[FI_TGotoWindowController makeTouchBar];
-[FI_TGotoWindowController touchBar:makeItemForIdentifier:];
-[FI_TGotoWindowController errorMsgText];
-[FI_TGotoWindowController setErrorMsgText:];
-[FI_TGotoWindowController isGoingToFolder];
-[FI_TGotoWindowController setIsGoingToFolder:];
-[FI_TGotoWindowController isAutoCompleting];
-[FI_TGotoWindowController setIsAutoCompleting:];
-[FI_TGotoWindowController isAutoCompleteUIVisible];
-[FI_TGotoWindowController setIsAutoCompleteUIVisible:];
-[FI_TGotoWindowController allowLeftoverLastPathComponent];
-[FI_TGotoWindowController setAllowLeftoverLastPathComponent:];

@end

@interface FI_TGridLayoutController : NSObject {
    /* instance variables */
    {CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}} _anchoredCellFrame;
}

@property (T{CGRect={CGPoint=dd}{CGSize=dd}},D) anchoredCellFrame;

/* instance methods */
-[FI_TGridLayoutController delegate];
-[FI_TGridLayoutController anchoredCellFrame];
-[FI_TGridLayoutController setAnchoredCellFrame:];
-[FI_TGridLayoutController gridSize];
-[FI_TGridLayoutController _anchorForIndex:totalNumGridSpots:];
-[FI_TGridLayoutController anchorForIndex:];
-[FI_TGridLayoutController nextMajorIndexFromIndex:];
-[FI_TGridLayoutController snapIndexes:ofAnchorPointsToGrid:unique:];
-[FI_TGridLayoutController findAvailableAnchorPoints:occupiedAnchorPoints:];
-[FI_TGridLayoutController occupyGridSpots:];
-[FI_TGridLayoutController _buildOccupiedGridMap:inIndexesToTryToSnap:outIndexesToSnap:outIndexesToPlace:];

@end

@interface FI_TGroupHeaderTextSizeTransformer : NSValueTransformer

/* instance methods */
-[FI_TGroupHeaderTextSizeTransformer transformedValue:];

@end

@interface FI_TGroupTitleTextCell : FI_TTextCell

/* instance methods */
-[FI_TGroupTitleTextCell accessibilityIsAttributeSettable:];
-[FI_TGroupTitleTextCell accessibilitySetValue:forAttribute:];

@end

@interface FI_TGroupTitleTextField : FI_TTextField

/* class methods */
+[FI_TGroupTitleTextField cellClass];

/* instance methods */
-[FI_TGroupTitleTextField awakeCommon];

@end

@interface FI_THyperlinkButtonCell : FI_TButtonCell

/* instance methods */
-[FI_THyperlinkButtonCell initCommon];
-[FI_THyperlinkButtonCell setEnabled:];
-[FI_THyperlinkButtonCell setTitle:];
-[FI_THyperlinkButtonCell setAttributedTitle:];
-[FI_THyperlinkButtonCell updateTitleColor];

@end

@interface FI_TICloudAccountManager : NSObject <TCoalescingNodeObserverProtocol> {
    /* instance variables */
    {TriStateBool="fState"i} fLoggedIntoICloud;
    {TriStateBool="fState"i} fICloudDriveEnabled;
    {TriStateBool="fState"i} fUserHasDeclinedUpgrade;
    {TriStateBool="fState"i} fFirstSyncComplete;
    {TriStateBool="fState"i} fSynchingDesktop;
    {TriStateBool="fState"i} fSynchingDocuments;
    {TriStateBool="fState"i} fIsOverQuota;
    {TriStateBool="fState"i} fAppSynchingDocuments;
    {TNSRef<BRContainer, void>="fRef"@"BRContainer"} fDefaultContainer;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _providersContainer;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _desktopInHome;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _documentsInHome;
    {shared_ptr<TCoalescingNodeObserverCocoaBridge>="__ptr_"^{TCoalescingNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _homeObserver;
    {shared_ptr<TCoalescingNodeObserverCocoaBridge>="__ptr_"^{TCoalescingNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _providersObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} fiCloudAccountTokenDidChangeObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} fContainerListDidChangeObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} fOverQuotaObserver;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TICloudAccountManager checkForFileProviderChanges];
+[FI_TICloudAccountManager postStatusChange];
+[FI_TICloudAccountManager postOverQuotaChange];
+[FI_TICloudAccountManager singleton];
+[FI_TICloudAccountManager userIsSynchingDocuments];
+[FI_TICloudAccountManager userHasDeclinedUpgrade];
+[FI_TICloudAccountManager firstSyncCompleted];
+[FI_TICloudAccountManager showICloudDriveContent];
+[FI_TICloudAccountManager iCloudAccountManagementAvailable];
+[FI_TICloudAccountManager signedIniCloud];
+[FI_TICloudAccountManager shouldDisambiguateDesktopAndDocuments];
+[FI_TICloudAccountManager desktopIsInTheCloud];
+[FI_TICloudAccountManager documentsIsInTheCloud];
+[FI_TICloudAccountManager accountIsOverQuota];
+[FI_TICloudAccountManager appSyncingDocuments];
+[FI_TICloudAccountManager isMaxTier];

/* instance methods */
-[FI_TICloudAccountManager iCloudAccountAvailabilityChanged];
-[FI_TICloudAccountManager _init];
-[FI_TICloudAccountManager dealloc];
-[FI_TICloudAccountManager invalidate];
-[FI_TICloudAccountManager postFPProviderChange];
-[FI_TICloudAccountManager providerAdded:];
-[FI_TICloudAccountManager providerRemoved:];
-[FI_TICloudAccountManager coalescingNodeObserver:nodesAdded:toObservedNode:];
-[FI_TICloudAccountManager coalescingNodeObserver:openSyncCompleted:];
-[FI_TICloudAccountManager coalescingNodeObserver:nodesChanged:inObservedNode:];
-[FI_TICloudAccountManager coalescingNodeObserver:nodesDeleted:fromObservedNode:];
-[FI_TICloudAccountManager computeIsOverQuota];
-[FI_TICloudAccountManager computeLoginState];
-[FI_TICloudAccountManager updateLoginState:userHasDeclinedUpgrade:firstSyncDownComplete:syncDesktop:syncDocuments:loggedIntoIcloud:];
-[FI_TICloudAccountManager isSynchingDocuments];
-[FI_TICloudAccountManager isSignedIntoICloud];
-[FI_TICloudAccountManager hasDeclinedUpgrade];
-[FI_TICloudAccountManager firstSyncHasCompleted];
-[FI_TICloudAccountManager isOverQuota];
-[FI_TICloudAccountManager desktopInTheCloud];
-[FI_TICloudAccountManager documentsInTheCloud];
-[FI_TICloudAccountManager appIsSyncingDocuments];

@end

@interface FI_TICloudBadgeButton : FI_TButton {
    /* instance variables */
    B _inBatchUpdate;
    B _selected;
    B _dimmed;
    B _active;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _primaryToolTip;
    i _context;
    i _bladeRunnerBadge;
    q _backgroundStyle;
}

@property (TB,N,GisInBatchUpdate,V_inBatchUpdate) inBatchUpdate;
@property (TB,N,GisDimmed,V_dimmed) dimmed;
@property (TB,N,GisActive,V_active) active;
@property (Ti,N,V_context) context;
@property (Ti,N,V_bladeRunnerBadge) bladeRunnerBadge;

/* instance methods */
-[FI_TICloudBadgeButton initCommon];
-[FI_TICloudBadgeButton iCloudBadgeImageWithMouseDown:];
-[FI_TICloudBadgeButton prepareForReuse];
-[FI_TICloudBadgeButton setBackgroundStyle:];
-[FI_TICloudBadgeButton setSelected:];
-[FI_TICloudBadgeButton setDimmed:];
-[FI_TICloudBadgeButton setActive:];
-[FI_TICloudBadgeButton setContext:];
-[FI_TICloudBadgeButton SetBladeRunnerBadge:];
-[FI_TICloudBadgeButton setInBatchUpdate:];
-[FI_TICloudBadgeButton setToolTip:];
-[FI_TICloudBadgeButton viewDidChangeEffectiveAppearance];
-[FI_TICloudBadgeButton updateBadgeImage];
-[FI_TICloudBadgeButton hitTest:];
-[FI_TICloudBadgeButton acceptsFirstResponder];
-[FI_TICloudBadgeButton accessibilityLabel];
-[FI_TICloudBadgeButton isInBatchUpdate];
-[FI_TICloudBadgeButton isDimmed];
-[FI_TICloudBadgeButton isActive];
-[FI_TICloudBadgeButton context];
-[FI_TICloudBadgeButton bladeRunnerBadge];
-[FI_TICloudBadgeButton setBladeRunnerBadge:];

@end

@interface FI_TICloudBadgePlaceholderView : FI_TUpdateLayerView {
    /* instance variables */
    B _selected;
    B _dimmed;
    B _active;
    B _isMouseDown;
    i _context;
    i _badge;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _clickHandler;
}

@property (TB,GisSelected,V_selected) selected;
@property (TB,GisDimmed,V_dimmed) dimmed;
@property (TB,GisActive,V_active) active;
@property (Ti,V_context) context;
@property (Ti,N,V_badge) badge;

/* instance methods */
-[FI_TICloudBadgePlaceholderView initCommon];
-[FI_TICloudBadgePlaceholderView mouseDown:];
-[FI_TICloudBadgePlaceholderView mouseUp:];
-[FI_TICloudBadgePlaceholderView mouseDragged:];
-[FI_TICloudBadgePlaceholderView badgeImage];
-[FI_TICloudBadgePlaceholderView setBadge:];
-[FI_TICloudBadgePlaceholderView setClickHandler:];
-[FI_TICloudBadgePlaceholderView acceptsFirstResponder];
-[FI_TICloudBadgePlaceholderView acceptsFirstMouse:];
-[FI_TICloudBadgePlaceholderView isSelected];
-[FI_TICloudBadgePlaceholderView setSelected:];
-[FI_TICloudBadgePlaceholderView isDimmed];
-[FI_TICloudBadgePlaceholderView setDimmed:];
-[FI_TICloudBadgePlaceholderView isActive];
-[FI_TICloudBadgePlaceholderView setActive:];
-[FI_TICloudBadgePlaceholderView context];
-[FI_TICloudBadgePlaceholderView setContext:];
-[FI_TICloudBadgePlaceholderView badge];

@end

@interface FI_TICloudDriveSpaceObserver : NSObject {
    /* instance variables */
    q _freeSpace;
    {TNSRef<NSOperationQueue, void>="fRef"@"NSOperationQueue"} _operationQueue;
    {TNSRef<NSTimer, void>="fRef"@"NSTimer"} _pollingTimer;
}

@property (Tq,N,V_freeSpace) freeSpace;

/* class methods */
+[FI_TICloudDriveSpaceObserver singleton];
+[FI_TICloudDriveSpaceObserver fetchFreeSpaceNow];

/* instance methods */
-[FI_TICloudDriveSpaceObserver _init];
-[FI_TICloudDriveSpaceObserver dealloc];
-[FI_TICloudDriveSpaceObserver fetchFreeSpace];
-[FI_TICloudDriveSpaceObserver startObserving];
-[FI_TICloudDriveSpaceObserver stopObserving];
-[FI_TICloudDriveSpaceObserver freeSpace];
-[FI_TICloudDriveSpaceObserver setFreeSpace:];

@end

@interface FI_TICloudNoDocumentsView : FI_TUpdateLayerView {
    /* instance variables */
    {TNSRef<NSView, void>="fRef"@"NSView"} _dropTargetView;
}

@property (T@"NSView",&,D,N) dropTargetView;

/* instance methods */
-[FI_TICloudNoDocumentsView dropTargetView];
-[FI_TICloudNoDocumentsView setDropTargetView:];
-[FI_TICloudNoDocumentsView draggingEntered:];
-[FI_TICloudNoDocumentsView draggingUpdated:];
-[FI_TICloudNoDocumentsView draggingExited:];
-[FI_TICloudNoDocumentsView prepareForDragOperation:];
-[FI_TICloudNoDocumentsView performDragOperation:];
-[FI_TICloudNoDocumentsView concludeDragOperation:];
-[FI_TICloudNoDocumentsView draggingEnded:];
-[FI_TICloudNoDocumentsView wantsPeriodicDraggingUpdates];
-[FI_TICloudNoDocumentsView updateDraggingItemsForDrag:];

@end

@interface FI_TICloudNoDocumentsViewController : FI_TViewController {
    /* instance variables */
    @"FI_TImageView" _cloudAndAppImageView;
    @"FI_TView" _cloudAndAppView;
    @"FI_TImageView" _cloudImageView;
    @"FI_TImageView" _appIconImageView;
    @"FI_TTextField" _appInfoTextFld;
    @"FI_TTextField" _explanationTextFld;
    @"NSButton" _upgradeButton;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _backingPropertiesChangedObserver;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _target;
    B _isUpgradeToICloudUI;
}

@property (T{TFENode=^{OpaqueNodeRef}},R,N,V_target) target;
@property (T@"NSView",&,N) dropTargetView;

/* instance methods */
-[FI_TICloudNoDocumentsViewController initWithTarget:];
-[FI_TICloudNoDocumentsViewController viewLoaded];
-[FI_TICloudNoDocumentsViewController nibName];
-[FI_TICloudNoDocumentsViewController dropTargetView];
-[FI_TICloudNoDocumentsViewController setDropTargetView:];
-[FI_TICloudNoDocumentsViewController learnAboutICloudBtnPressed:];
-[FI_TICloudNoDocumentsViewController upgradeToiCloudDrive:];
-[FI_TICloudNoDocumentsViewController target];

@end

@interface FI_TICloudProgressObserver : NSObject {
    /* instance variables */
    @"NSString" _iCloudDriveStatus;
    d _percentageComplete;
    {TNSRef<NSObject, void>="fRef"@"NSObject"} _subscriber;
    {TNSRef<FI_TInternalCloudProgressObserver, void>="fRef"@"FI_TInternalCloudProgressObserver"} _internalObserver;
}

@property (T@"NSString",C,N,V_iCloudDriveStatus) iCloudDriveStatus;
@property (Td,N,V_percentageComplete) percentageComplete;
@property (T@"NSArray",R,D) progresses;

/* class methods */
+[FI_TICloudProgressObserver singleton];

/* instance methods */
-[FI_TICloudProgressObserver _init];
-[FI_TICloudProgressObserver dealloc];
-[FI_TICloudProgressObserver startObserving];
-[FI_TICloudProgressObserver stopObserving];
-[FI_TICloudProgressObserver progresses];
-[FI_TICloudProgressObserver iCloudDriveStatus];
-[FI_TICloudProgressObserver setICloudDriveStatus:];
-[FI_TICloudProgressObserver percentageComplete];
-[FI_TICloudProgressObserver setPercentageComplete:];

@end

@interface FI_TICloudStatusCellView : FI_TListBaseCellView <TICloudBadgeButtonContainer, TInlineProgressViewContainer> {
    /* instance variables */
    {TNSRef<NSLayoutGuide, void>="fRef"@"NSLayoutGuide"} _badgeViewLayoutGuide;
    {TNSRef<FI_TICloudBadgeButton, void>="fRef"@"FI_TICloudBadgeButton"} _iCloudBadgeImageButton;
    {TNSRef<FI_TInlineProgressView, void>="fRef"@"FI_TInlineProgressView"} _progressView;
    {TICloudStateCoordinator="fBRBadgePrevious"i"fBRBadgeCurrent"i"fProgressStatus"{TNodeProgressStatus="fIcon"{TIconRef="fIconRef"{TRef<OpaqueIconRef *, TRetainReleasePolicy<IconRef> >="fRef"^{OpaqueIconRef}}}"fOperationState"I"fPercentageDone"f"fOperationType"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fCancellable"B"fCancelled"B"fPausable"B"fUserDownload"B"fImage"{TNSRef<NSImage, void>="fRef"@"NSImage"}"fDownloadPercentageDone"f"fDownloadTotalSize"q"fDownloadCompletedSize"q"fUploadPercentageDone"f"fUploadTotalSize"q"fUploadCompletedSize"q}"incrementalProgress"d} _iCloudStateCoordinator;
    {CGSize="width"d"height"d} _shortTitlePreferredSize;
}

@property (T{CGSize=dd},N,V_shortTitlePreferredSize) shortTitlePreferredSize;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TICloudStatusCellView initWithFrame:];
-[FI_TICloudStatusCellView setTitleFont:];
-[FI_TICloudStatusCellView prepareForReuse];
-[FI_TICloudStatusCellView setDimmed:];
-[FI_TICloudStatusCellView setICloudBadge:toolTip:clickHandler:];
-[FI_TICloudStatusCellView setProgressStatus:];
-[FI_TICloudStatusCellView updateProgressView];
-[FI_TICloudStatusCellView updateTitleTextField];
-[FI_TICloudStatusCellView shortTitlePreferredSize];
-[FI_TICloudStatusCellView setShortTitlePreferredSize:];

@end

@interface FI_TIconAndTextCell : FI_TMarginedTextCell {
    /* instance variables */
    {TIconRef="fIconRef"{TRef<OpaqueIconRef *, TRetainReleasePolicy<IconRef> >="fRef"^{OpaqueIconRef}}} _icon;
    {CGSize="width"d"height"d} _iconSize;
    d _iconToTextSpacing;
    B _showIcon;
}

@property (T{CGSize=dd},V_iconSize) iconSize;
@property (Td,N,V_iconToTextSpacing) iconToTextSpacing;
@property (TB,V_showIcon) showIcon;

/* instance methods */
-[FI_TIconAndTextCell initCommon];
-[FI_TIconAndTextCell copyWithZone:];
-[FI_TIconAndTextCell setIcon:];
-[FI_TIconAndTextCell icon];
-[FI_TIconAndTextCell titleRectForBounds:];
-[FI_TIconAndTextCell imageRectForBounds:];
-[FI_TIconAndTextCell cellSizeForBounds:];
-[FI_TIconAndTextCell drawIconWithFrame:];
-[FI_TIconAndTextCell drawInteriorWithFrame:inView:];
-[FI_TIconAndTextCell drawWithExpansionFrame:inView:];
-[FI_TIconAndTextCell highlightColorWithFrame:inView:];
-[FI_TIconAndTextCell hitTestForEvent:inRect:ofView:];
-[FI_TIconAndTextCell iconSize];
-[FI_TIconAndTextCell setIconSize:];
-[FI_TIconAndTextCell iconToTextSpacing];
-[FI_TIconAndTextCell setIconToTextSpacing:];
-[FI_TIconAndTextCell showIcon];
-[FI_TIconAndTextCell setShowIcon:];

@end

@interface FI_TIconCollectionGroupHeaderView : FI_TUpdateLayerView <NSCollectionViewReusable, NSCollectionViewSectionHeaderView, NSCollectionViewSectionHeaderViewPrivate> {
    /* instance variables */
    @"NSStackView" _stackView;
    @"FI_TImageView" _tagImageView;
    @"FI_TTextField" _titleField;
    @"FI_TButton" _collapseButton;
    @"FI_TUpdateLayerView" _topHorizontalLineView;
    {TNSRef<NSView, void>="fRef"@"NSView"} _blurBackgroundView;
    Q _nodeCount;
    B _isCollapsed;
    B _isCollapseButtonHiddenManually;
    c _isFloating;
}

@property (T@"NSImage",&,D,N) tagImage;
@property (T@"NSString",C,D,N) titleStr;
@property (TQ,N,V_nodeCount) nodeCount;
@property (TB,N,GisCollapsed,V_isCollapsed) collapsed;
@property (TB,D,N,GisCollapseButtonHidden) collapseButtonHidden;
@property (TB,N,GisCollapseButtonHiddenManually,V_isCollapseButtonHiddenManually) collapseButtonHiddenManually;
@property (Tc,GisFloating,V_isFloating) floating;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;
@property (T@"NSString",C) identifier;
@property (T@"NSString",R) reuseIdentifier;
@property (T@"NSButton",W) sectionCollapseButton;

/* class methods */
+[FI_TIconCollectionGroupHeaderView nibName];
+[FI_TIconCollectionGroupHeaderView titleFont];
+[FI_TIconCollectionGroupHeaderView titleColor];
+[FI_TIconCollectionGroupHeaderView buttonTitleFont];
+[FI_TIconCollectionGroupHeaderView buttonTitleColor];

/* instance methods */
-[FI_TIconCollectionGroupHeaderView initCommon];
-[FI_TIconCollectionGroupHeaderView awakeFromNib];
-[FI_TIconCollectionGroupHeaderView tagImage];
-[FI_TIconCollectionGroupHeaderView setTagImage:];
-[FI_TIconCollectionGroupHeaderView titleStr];
-[FI_TIconCollectionGroupHeaderView setTitleStr:];
-[FI_TIconCollectionGroupHeaderView setNodeCount:];
-[FI_TIconCollectionGroupHeaderView setCollapsed:];
-[FI_TIconCollectionGroupHeaderView isCollapseButtonHidden];
-[FI_TIconCollectionGroupHeaderView setCollapseButtonHidden:];
-[FI_TIconCollectionGroupHeaderView setCollapseButtonPressedFunc:];
-[FI_TIconCollectionGroupHeaderView isFloating];
-[FI_TIconCollectionGroupHeaderView setFloating:];
-[FI_TIconCollectionGroupHeaderView layout];
-[FI_TIconCollectionGroupHeaderView updateLayer];
-[FI_TIconCollectionGroupHeaderView reuseIdentifier];
-[FI_TIconCollectionGroupHeaderView sectionCollapseButton];
-[FI_TIconCollectionGroupHeaderView nodeCount];
-[FI_TIconCollectionGroupHeaderView isCollapsed];
-[FI_TIconCollectionGroupHeaderView isCollapseButtonHiddenManually];
-[FI_TIconCollectionGroupHeaderView setCollapseButtonHiddenManually:];

@end

@interface FI_TIconCollectionView : FI_TIconOrGalleryCollectionView

@property (T@"NSObject<TIconOrGalleryCollectionViewDelegateProtocol>",W,D,N) collectionViewDelegate;

/* instance methods */
-[FI_TIconCollectionView collectionViewDelegate];
-[FI_TIconCollectionView setCollectionViewDelegate:];
-[FI_TIconCollectionView iconViewForIndexPath:];
-[FI_TIconCollectionView iconViewForNode:];
-[FI_TIconCollectionView popoverAnchorViewForNode:];

@end

@interface FI_TIconCollectionViewController : FI_TIconOrGalleryCollectionViewController <TUpdateLayoutControllerSuspenderProtocol, TInfoExtractorDelegate, TDesktopInlinePreviewDataSource> {
    /* instance variables */
    d _gridSpacing;
    B _isTitleOnBottom;
    B _showItemInfo;
    B _isKeepArranged;
    B _isSnapToGrid;
    i _backgroundType;
    {TNSRef<NSColor, void>="fRef"@"NSColor"} _backgroundColor;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _backgroundImage;
    B _isUpdateLayoutControllerSuspended;
    B _isUpdateLayoutControllerDirty;
    {TriStateBool="fState"i} _hasNewDocumentButton;
    {TNSRef<FI_TIconView, void>="fRef"@"FI_TIconView"} _iconViewForDragImage;
    {TNSRef<FI_TDesktopInlinePreviewController, void>="fRef"@"FI_TDesktopInlinePreviewController"} _inlinePreviewController;
    B _isUpdateInlinePreviewSuspended;
    {shared_ptr<TInfoExtractorController>="__ptr_"^{TInfoExtractorController}"__cntrl_"^{__shared_weak_count}} _infoController;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _iconSizeSliderWillChangeObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _iconSizeSliderDidChangeObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _gridSpacingSliderWillChangeObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _gridSpacingSliderDidChangeObserver;
}

@property (TB,N,GisKeepArranged,V_isKeepArranged) keepArranged;
@property (TB,N,GisSnapToGrid,V_isSnapToGrid) snapToGrid;
@property (Td,N,V_gridSpacing) gridSpacing;
@property (Ti,D,N) arrangeBy;
@property (Ti,N,V_backgroundType) backgroundType;
@property (T@"NSColor",&,D,N) backgroundColor;
@property (T@"NSImage",&,D,N) backgroundImage;
@property (TB,N,GisTitleOnBottom,V_isTitleOnBottom) titleOnBottom;
@property (TB,N,V_showItemInfo) showItemInfo;
@property (TB,N,V_isUpdateLayoutControllerSuspended) isUpdateLayoutControllerSuspended;
@property (TB,N,V_isUpdateLayoutControllerDirty) isUpdateLayoutControllerDirty;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TIconCollectionViewController initCommon];
-[FI_TIconCollectionViewController viewLoaded];
-[FI_TIconCollectionViewController aboutToTearDown];
-[FI_TIconCollectionViewController nibName];
-[FI_TIconCollectionViewController viewStyle];
-[FI_TIconCollectionViewController iconCollectionView];
-[FI_TIconCollectionViewController iconImageForNode:];
-[FI_TIconCollectionViewController configureCollectionViewItem:forNode:];
-[FI_TIconCollectionViewController configureIconView:forNode:];
-[FI_TIconCollectionViewController updateInlineProgressForIconView:node:];
-[FI_TIconCollectionViewController nodesWithViews];
-[FI_TIconCollectionViewController reloadIconsInView];
-[FI_TIconCollectionViewController itemIdentifier];
-[FI_TIconCollectionViewController registerCollectionViewItemClassOrNib];
-[FI_TIconCollectionViewController selectionIndexPathsChanged:];
-[FI_TIconCollectionViewController browserViewState];
-[FI_TIconCollectionViewController restoreBrowserViewState:];
-[FI_TIconCollectionViewController saveScrollPosition];
-[FI_TIconCollectionViewController iconFrameForNode:];
-[FI_TIconCollectionViewController validateContextMenuSortByDate:];
-[FI_TIconCollectionViewController cmdContextMenuSortByDate:];
-[FI_TIconCollectionViewController validateContextMenuSortByName:];
-[FI_TIconCollectionViewController cmdContextMenuSortByName:];
-[FI_TIconCollectionViewController validateContextMenuSortByTags:];
-[FI_TIconCollectionViewController cmdContextMenuSortByTags:];
-[FI_TIconCollectionViewController menu:prepareForLocation:inView:];
-[FI_TIconCollectionViewController menuWillOpen:];
-[FI_TIconCollectionViewController invalidateThumbnailForKeyNodes:];
-[FI_TIconCollectionViewController invalidateInfoTextForKeyNodes:];
-[FI_TIconCollectionViewController updateSubtitleForIconView:node:];
-[FI_TIconCollectionViewController registerContainerWithNodeKeyCache:];
-[FI_TIconCollectionViewController unregisterContainerWithNodeKeyCache:];
-[FI_TIconCollectionViewController invalidateKeyNodes:forThumbnails:];
-[FI_TIconCollectionViewController updateLayoutController];
-[FI_TIconCollectionViewController updateLayoutController:];
-[FI_TIconCollectionViewController invalidateLayoutForNodes:];
-[FI_TIconCollectionViewController invalidateLayoutForIndexPaths:];
-[FI_TIconCollectionViewController invalidateLayout];
-[FI_TIconCollectionViewController iconCollectionViewKeepArrangedLayout];
-[FI_TIconCollectionViewController isInFreeFormLayout];
-[FI_TIconCollectionViewController isGroupingByDate];
-[FI_TIconCollectionViewController sectionIsCollapsed:];
-[FI_TIconCollectionViewController collapse:section:];
-[FI_TIconCollectionViewController collapseNewSections:firstPopulation:];
-[FI_TIconCollectionViewController setInitialConfigInProgress:];
-[FI_TIconCollectionViewController setIconSize:];
-[FI_TIconCollectionViewController setTextSize:];
-[FI_TIconCollectionViewController setGridSpacing:];
-[FI_TIconCollectionViewController arrangeBy];
-[FI_TIconCollectionViewController setArrangeBy:];
-[FI_TIconCollectionViewController setKeepArranged:];
-[FI_TIconCollectionViewController setTitleOnBottom:];
-[FI_TIconCollectionViewController setShowIconPreview:];
-[FI_TIconCollectionViewController setShowItemInfo:];
-[FI_TIconCollectionViewController isSubtitleEnabled];
-[FI_TIconCollectionViewController setBackgroundType:];
-[FI_TIconCollectionViewController backgroundColor];
-[FI_TIconCollectionViewController shouldDrawSelectionBordered];
-[FI_TIconCollectionViewController updateDrawSelectionBordered];
-[FI_TIconCollectionViewController effectiveBackgroundColor];
-[FI_TIconCollectionViewController updateIconsToBackgroundColor];
-[FI_TIconCollectionViewController setBackgroundColor:];
-[FI_TIconCollectionViewController backgroundImage];
-[FI_TIconCollectionViewController setBackgroundImage:];
-[FI_TIconCollectionViewController viewOptionSliderWillChangeForNode:];
-[FI_TIconCollectionViewController viewOptionSliderDidChangeForNode:];
-[FI_TIconCollectionViewController privateBindSettings];
-[FI_TIconCollectionViewController nextNodeInViewAfter:];
-[FI_TIconCollectionViewController makeDragImageIconViewForNode:];
-[FI_TIconCollectionViewController determineSnapToGridStateForDrag];
-[FI_TIconCollectionViewController validateDrop:proposedIndexPath:dropOperation:dropTargetNode:outDropTargetNodeAcceptsDrop:];
-[FI_TIconCollectionViewController receivePrivateDrag:];
-[FI_TIconCollectionViewController receiveDrop:draggingInfo:];
-[FI_TIconCollectionViewController setAllowsDraggingFilesIn:];
-[FI_TIconCollectionViewController getFreeFormLayoutGridSize:firstIconAnchorPoint:];
-[FI_TIconCollectionViewController updateSpatialDataAfterGridSizeChange:oldFirstIconAnchorPoint:];
-[FI_TIconCollectionViewController handleMouseUp:];
-[FI_TIconCollectionViewController dataSourceChanged:];
-[FI_TIconCollectionViewController dataSourceChanged_buildInsert::::];
-[FI_TIconCollectionViewController configureGroupNodes:firstPopulation:];
-[FI_TIconCollectionViewController performBatchUpdatesCompletionHandler::::::];
-[FI_TIconCollectionViewController reusingDataSource];
-[FI_TIconCollectionViewController insertOrResortIndexOffset];
-[FI_TIconCollectionViewController dataSourceItemsDidChange:];
-[FI_TIconCollectionViewController collectionView:numberOfChildrenOfRepresentedObject:];
-[FI_TIconCollectionViewController collectionView:child:ofRepresentedObject:];
-[FI_TIconCollectionViewController collectionView:viewForSupplementaryElementOfKind:atIndexPath:];
-[FI_TIconCollectionViewController collectionView:layout:referenceSizeForHeaderInSection:];
-[FI_TIconCollectionViewController collectionView:writeItemsAtIndexPaths:toPasteboard:];
-[FI_TIconCollectionViewController collectionView:shouldSelectItemsAtIndexPaths:];
-[FI_TIconCollectionViewController collectionView:shouldChangeItemsAtIndexPaths:toHighlightState:];
-[FI_TIconCollectionViewController collectionView:willDisplayItem:forRepresentedObjectAtIndexPath:];
-[FI_TIconCollectionViewController collectionView:didEndDisplayingItem:forRepresentedObjectAtIndexPath:];
-[FI_TIconCollectionViewController collectionView:didSelectItemsAtIndexPaths:];
-[FI_TIconCollectionViewController collectionView:didDeselectItemsAtIndexPaths:];
-[FI_TIconCollectionViewController updateDraggingItemsForDrag:dropTargetView:];
-[FI_TIconCollectionViewController concludeDragOperation:dropTargetView:];
-[FI_TIconCollectionViewController quickLookSharedPreviewView];
-[FI_TIconCollectionViewController inlinePreviewLayerIsInWindowServer];
-[FI_TIconCollectionViewController inlinePreviewPropertiesForItem:];
-[FI_TIconCollectionViewController inlinePreviewFrameForItem:inHostingView:];
-[FI_TIconCollectionViewController inlinePreviewContentFrameForItem:inHostingView:];
-[FI_TIconCollectionViewController inlinePreviewWillLoadForItem:];
-[FI_TIconCollectionViewController inlinePreviewIsVisible:forItem:];
-[FI_TIconCollectionViewController updateInlinePreviewEnabledState];
-[FI_TIconCollectionViewController inlinePreviewMouseDown:];
-[FI_TIconCollectionViewController updateICloudBadgeForIconView:node:];
-[FI_TIconCollectionViewController updateDimmedForIconView:node:];
-[FI_TIconCollectionViewController updateScreenTimeBadgeForIconView:node:];
-[FI_TIconCollectionViewController updateSyncBadgeForIconView:node:];
-[FI_TIconCollectionViewController gridSpacing];
-[FI_TIconCollectionViewController isKeepArranged];
-[FI_TIconCollectionViewController isSnapToGrid];
-[FI_TIconCollectionViewController setSnapToGrid:];
-[FI_TIconCollectionViewController isTitleOnBottom];
-[FI_TIconCollectionViewController showItemInfo];
-[FI_TIconCollectionViewController backgroundType];
-[FI_TIconCollectionViewController isUpdateLayoutControllerSuspended];
-[FI_TIconCollectionViewController setIsUpdateLayoutControllerSuspended:];
-[FI_TIconCollectionViewController isUpdateLayoutControllerDirty];
-[FI_TIconCollectionViewController setIsUpdateLayoutControllerDirty:];

@end

@interface FI_TIconCollectionViewKeepArrangedLayout : NSCollectionViewFlowLayout {
    /* instance variables */
    {vector<double, std::__1::allocator<double> >="__begin_"^d"__end_"^d"__end_cap_"{__compressed_pair<double *, std::__1::allocator<double> >="__value_"^d}} _columnOffsets;
    B _isJustifiedLayout;
}

@property (TB,GisJustifiedLayout,V_isJustifiedLayout) justifiedLayout;

/* instance methods */
-[FI_TIconCollectionViewKeepArrangedLayout setInterItemSpacingForIconSize:titleOnBottom:];
-[FI_TIconCollectionViewKeepArrangedLayout invalidateLayoutWithContext:];
-[FI_TIconCollectionViewKeepArrangedLayout _adjustItemLayoutAttributes:byXOffset:];
-[FI_TIconCollectionViewKeepArrangedLayout prepareLayout];
-[FI_TIconCollectionViewKeepArrangedLayout layoutAttributesForItemAtIndexPath:];
-[FI_TIconCollectionViewKeepArrangedLayout layoutAttributesForElementsInRect:];
-[FI_TIconCollectionViewKeepArrangedLayout isJustifiedLayout];
-[FI_TIconCollectionViewKeepArrangedLayout setJustifiedLayout:];

@end

@interface FI_TIconOrGalleryCollectionView : FI_TCollectionView <TShrinkToFitDelegateProtocol> {
    /* instance variables */
    {TNSRef<FI_TShrinkToFitController, void>="fRef"@"FI_TShrinkToFitController"} _stfController;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _nodeBeingEdited;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TIconOrGalleryCollectionView startEditingWithNode:renameOp:afterDelay:];
-[FI_TIconOrGalleryCollectionView stopEditing:];
-[FI_TIconOrGalleryCollectionView updateSTFEditorLocation];
-[FI_TIconOrGalleryCollectionView nodeBeingEdited];
-[FI_TIconOrGalleryCollectionView iconOrGalleryCollectionViewDelegate];
-[FI_TIconOrGalleryCollectionView shrinkToFitTextViewAboutToOpen];
-[FI_TIconOrGalleryCollectionView shrinkToFitTextViewEditingComplete:];
-[FI_TIconOrGalleryCollectionView shrinkToFitTextViewAboutToClose];
-[FI_TIconOrGalleryCollectionView viewAtLocalPoint:];
-[FI_TIconOrGalleryCollectionView hitTestInIconViewIcon:];
-[FI_TIconOrGalleryCollectionView hitTestInIconViewText:];
-[FI_TIconOrGalleryCollectionView hitTestInIconViewIconOrText:];

@end

@interface FI_TIconOrGalleryCollectionViewController : FI_TBaseCollectionViewController <TIconOrGalleryCollectionViewDelegateProtocol> {
    /* instance variables */
    B _doubleClickOnMouseUp;
    B _startEditingOnMouseUp;
    {CGPoint="x"d"y"d} _initialClickAt;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _clipViewBoundsDidChangeObserver;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _nodeClickedOnMouseDown;
    {TNSRef<FI_TBrowserImmediateActionGestureRecognizerDelegate, void>="fRef"@"FI_TBrowserImmediateActionGestureRecognizerDelegate"} _immediateActionGestureRecognizerDelegate;
    {TNSRef<NSImmediateActionGestureRecognizer, void>="fRef"@"NSImmediateActionGestureRecognizer"} _quickLookImmediateActionGestureRecognizer;
    {TNSRef<NSImmediateActionGestureRecognizer, void>="fRef"@"NSImmediateActionGestureRecognizer"} _renameImmediateActionGestureRecognizer;
    B _immediateActionGestureRecognizerDidRecognize;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TIconOrGalleryCollectionViewController viewLoaded];
-[FI_TIconOrGalleryCollectionViewController iconOrGalleryView];
-[FI_TIconOrGalleryCollectionViewController aboutToTearDown];
-[FI_TIconOrGalleryCollectionViewController nodeClickedOnMouseDown];
-[FI_TIconOrGalleryCollectionViewController startEditingWithNode:renameOp:];
-[FI_TIconOrGalleryCollectionViewController startEditingWithNode:renameOp:afterDelay:];
-[FI_TIconOrGalleryCollectionViewController stopEditing:];
-[FI_TIconOrGalleryCollectionViewController updateSTFEditorLocation];
-[FI_TIconOrGalleryCollectionViewController nodeBeingEdited];
-[FI_TIconOrGalleryCollectionViewController renameSelectedItem];
-[FI_TIconOrGalleryCollectionViewController shrinkToFitTextViewAboutToOpenForNode:];
-[FI_TIconOrGalleryCollectionViewController shrinkToFitTextViewEditingComplete:forNode:renameOp:];
-[FI_TIconOrGalleryCollectionViewController shrinkToFitTextViewAboutToCloseForNode:];
-[FI_TIconOrGalleryCollectionViewController inlinePreviewMouseDown:];
-[FI_TIconOrGalleryCollectionViewController handleMouseDown:];
-[FI_TIconOrGalleryCollectionViewController handleMouseDragged:];
-[FI_TIconOrGalleryCollectionViewController handleMouseUp:];
-[FI_TIconOrGalleryCollectionViewController _setUpImmediateActionGestureRecognizers];

@end

@interface FI_TIconSelectionView : FI_TUpdateLayerView {
    /* instance variables */
    {CGSize="width"d"height"d} _iconSize;
    B _showBorder;
}

@property (T{CGSize=dd},N,V_iconSize) iconSize;
@property (TB,N,V_showBorder) showBorder;

/* class methods */
+[FI_TIconSelectionView selectionPaddingForIconSize:];

/* instance methods */
-[FI_TIconSelectionView initCommon];
-[FI_TIconSelectionView setShowBorder:];
-[FI_TIconSelectionView setIconSize:];
-[FI_TIconSelectionView _backgroundColor];
-[FI_TIconSelectionView borderColor];
-[FI_TIconSelectionView borderWidth];
-[FI_TIconSelectionView cornerRadius];
-[FI_TIconSelectionView updateLayer];
-[FI_TIconSelectionView setHidden:];
-[FI_TIconSelectionView accessibilityIsIgnored];
-[FI_TIconSelectionView iconSize];
-[FI_TIconSelectionView showBorder];

@end

@interface FI_TIconSizeLabelTransformer : NSValueTransformer

/* instance methods */
-[FI_TIconSizeLabelTransformer transformedValue:];

@end

@interface FI_TIconSizeSliderValueTransformer : NSValueTransformer {
    /* instance variables */
    d _minSliderValue;
    d _maxSliderValue;
    d _minIconSize;
    d _maxIconSize;
    d _offset;
}

/* class methods */
+[FI_TIconSizeSliderValueTransformer transformedValueClass];
+[FI_TIconSizeSliderValueTransformer allowsReverseTransformation];

/* instance methods */
-[FI_TIconSizeSliderValueTransformer init];
-[FI_TIconSizeSliderValueTransformer transformedFloatValue:];
-[FI_TIconSizeSliderValueTransformer reverseTransformedFloatValue:];
-[FI_TIconSizeSliderValueTransformer transformedValue:];
-[FI_TIconSizeSliderValueTransformer reverseTransformedValue:];
-[FI_TIconSizeSliderValueTransformer setSliderValueMin:max:];
-[FI_TIconSizeSliderValueTransformer setIconSizeMin:max:];
-[FI_TIconSizeSliderValueTransformer setOffset:];
-[FI_TIconSizeSliderValueTransformer increase:];
-[FI_TIconSizeSliderValueTransformer decrease:];

@end

@interface FI_TIconSpatialDataController : NSObject {
    /* instance variables */
    {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} _lock;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _bulkSettingContainer;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _bulkSettingNodes;
    {vector<IconSpatialData, std::__1::allocator<IconSpatialData> >="__begin_"^{IconSpatialData}"__end_"^{IconSpatialData}"__end_cap_"{__compressed_pair<IconSpatialData *, std::__1::allocator<IconSpatialData> >="__value_"^{IconSpatialData}}} _bulkSettingSpatialData;
    q _settingSpatialDataInBulk;
    B _writeSpatialDataToDisk;
}

@property (TB,V_writeSpatialDataToDisk) writeSpatialDataToDisk;

/* instance methods */
-[FI_TIconSpatialDataController inBulkModeForParent:];
-[FI_TIconSpatialDataController setSpatialDataBulkMode:forParent:];
-[FI_TIconSpatialDataController saveSpatialData:forNode:];
-[FI_TIconSpatialDataController writeSpatialData:forNode:];
-[FI_TIconSpatialDataController writeSpatialDataInBulk:nodes:spatialData:];
-[FI_TIconSpatialDataController manuallyWriteSpatialDataInBulk:spatialData:];
-[FI_TIconSpatialDataController loadSpatialData:forNode:];
-[FI_TIconSpatialDataController loadSpatialDataBulk:forNodes:inContainer:];
-[FI_TIconSpatialDataController spatialDataFromNodePropertyList:];
-[FI_TIconSpatialDataController setSpatialData:inNodePropertyList:];
-[FI_TIconSpatialDataController setSpatialDataOnNode:fromNodePropertyList:];
-[FI_TIconSpatialDataController writeSpatialDataToDisk];
-[FI_TIconSpatialDataController setWriteSpatialDataToDisk:];

@end

@interface FI_TIconView : FI_TUpdateLayerView <TCollectionViewItemViewProtocol, TICloudBadgeButtonContainer, TImageAttachmentContainer, NSDraggingDestination, TMarkTornDown> {
    /* instance variables */
    {TNSRef<FI_TTrackingImageView, void>="fRef"@"FI_TTrackingImageView"} _iconView;
    {TNSRef<FI_TIconSelectionView, void>="fRef"@"FI_TIconSelectionView"} _iconSelectionView;
    {TNSRef<FI_TBasicImageView, void>="fRef"@"FI_TBasicImageView"} _badgeImageView;
    {TNSRef<FI_TBasicImageView, void>="fRef"@"FI_TBasicImageView"} _vendorBadgeImageView;
    {TNSRef<FI_TDesktopInlineProgressView, void>="fRef"@"FI_TDesktopInlineProgressView"} _inlineProgressView;
    {TNSRef<FI_TDesktopTitleBubbleView, void>="fRef"@"FI_TDesktopTitleBubbleView"} _titleBubbleView;
    {TNSRef<FI_TTextField, void>="fRef"@"FI_TTextField"} _subtitleField;
    {TICloudStateCoordinator="fBRBadgePrevious"i"fBRBadgeCurrent"i"fProgressStatus"{TNodeProgressStatus="fIcon"{TIconRef="fIconRef"{TRef<OpaqueIconRef *, TRetainReleasePolicy<IconRef> >="fRef"^{OpaqueIconRef}}}"fOperationState"I"fPercentageDone"f"fOperationType"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fCancellable"B"fCancelled"B"fPausable"B"fUserDownload"B"fImage"{TNSRef<NSImage, void>="fRef"@"NSImage"}"fDownloadPercentageDone"f"fDownloadTotalSize"q"fDownloadCompletedSize"q"fUploadPercentageDone"f"fUploadTotalSize"q"fUploadCompletedSize"q}"incrementalProgress"d} _iCloudStateCoordinator;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _iCloudDownloadHandler;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _iCloudSubtitleToolTip;
    {CGSize="width"d"height"d} _iconSize;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _titleStr;
    {TNSRef<NSFont, void>="fRef"@"NSFont"} _titleFont;
    {TNSRef<NSColor, void>="fRef"@"NSColor"} _titleFontColor;
    @"NSSet" _subtitleStringSet;
    {TNSRef<NSFont, void>="fRef"@"NSFont"} _subtitleFont;
    {TNSRef<NSColor, void>="fRef"@"NSColor"} _subtitleFontColor;
    d _gridSpacing;
    {vector<int, std::__1::allocator<int> >="__begin_"^i"__end_"^i"__end_cap_"{__compressed_pair<int *, std::__1::allocator<int> >="__value_"^i}} _tagColorIndexes;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _badgeImage;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _vendorBadgeImage;
    {TNSRef<NSColor, void>="fRef"@"NSColor"} _superViewsBackgroundColor;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _placeholderTagImage;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _imageAttachment;
    B _inlineProgressNeedsBaselineRefresh;
    B _isTitleOnBottom;
    B _isSelected;
    B _isDropTarget;
    B _isDragItem;
    B _isTitleEnabled;
    B _isSubtitleEnabled;
    B _isEditing;
    B _isSpringBlinkingOff;
    B _useActiveAppearance;
    B _isOverlappingTitle;
    B _isSelectionBordered;
    B _isTornDown;
    {TNSWeakPtr<NSObject<TDraggingDestinationDelegate,TSpringLoadingDestinationDelegate>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
    {TNSRef<NSAccessibilityCustomAction, void>="fRef"@"NSAccessibilityCustomAction"} _axOpenAction;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _titleBubbleViewHiddenBinder;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _titleBubbleViewSelectedBinder;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _subtitleFieldHiddenBinder;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _iconSelectionViewHiddenBinder;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _iconSelectionViewIconSizeBinder;
    B _titleDimmed;
}

@property (T@"NSObject<TDraggingDestinationDelegate><TSpringLoadingDestinationDelegate>",W,D) delegate;
@property (T{CGSize=dd},D) iconSize;
@property (T@"NSImage",C,D) iconImage;
@property (T@"NSString",C,D) titleStr;
@property (T@"NSFont",C,D) titleFont;
@property (T@"NSColor",C,D) titleFontColor;
@property (T@"NSFont",C) subtitleFont;
@property (T@"NSColor",C,D) subtitleFontColor;
@property (T@"NSSet",C,D) subtitleStringSet;
@property (T@"NSImage",C,D) badgeImage;
@property (T@"NSImage",C) vendorBadgeImage;
@property (Td,D) gridSpacing;
@property (Tr^{vector<int, std::__1::allocator<int> >=^i^i{__compressed_pair<int *, std::__1::allocator<int> >=^i}},D) tagColorIndexes;
@property (TB,D,GisIconHidden) iconHidden;
@property (TB,D,GisIconDimmed) iconDimmed;
@property (TB,GisTitleDimmed,V_titleDimmed) titleDimmed;
@property (TB,D,GisTitleOnBottom) titleOnBottom;
@property (TB,D,GisTitleEnabled) titleEnabled;
@property (TB,D,GisSubtitleEnabled) subtitleEnabled;
@property (TB,GisSelected,V_isSelected) selected;
@property (TB,GisSelectionBordered,V_isSelectionBordered) selectionBordered;
@property (TB,GisDropTarget,V_isDropTarget) dropTarget;
@property (TB,GisDragItem,V_isDragItem) dragItem;
@property (TB,GisEditing,V_isEditing) editing;
@property (TB,GisSpringBlinkingOff,V_isSpringBlinkingOff) springBlinkingOff;
@property (TB,V_useActiveAppearance) useActiveAppearance;
@property (TB,D,GisOverlappingTitle) overlappingTitle;
@property (TB,GisTornDown,V_isTornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TIconView iconSelectionViewClass];
+[FI_TIconView keyPathsForValuesAffectingIconSelectionViewIsHidden];
+[FI_TIconView keyPathsForValuesAffectingTitleBubbleViewIsSelected];
+[FI_TIconView keyPathsForValuesAffectingTitleBubbleViewIsHidden];
+[FI_TIconView keyPathsForValuesAffectingSubtitleFieldIsHidden];

/* instance methods */
-[FI_TIconView initCommon];
-[FI_TIconView aboutToTearDown];
-[FI_TIconView prepareForReuse];
-[FI_TIconView updateSuperViewsBackgroundColor:];
-[FI_TIconView popoverAnchorView];
-[FI_TIconView delegate];
-[FI_TIconView setDelegate:];
-[FI_TIconView iconImage];
-[FI_TIconView setIconImage:];
-[FI_TIconView iconSize];
-[FI_TIconView setIconSize:];
-[FI_TIconView titleStr];
-[FI_TIconView setTitleStr:];
-[FI_TIconView titleFont];
-[FI_TIconView setTitleFont:];
-[FI_TIconView titleFontSize];
-[FI_TIconView titleFontColor];
-[FI_TIconView _titleFontColor];
-[FI_TIconView setTitleFontColor:];
-[FI_TIconView setICloudBadge:toolTip:clickHandler:];
-[FI_TIconView setImageAttachment:toolTip:];
-[FI_TIconView subtitleStringSet];
-[FI_TIconView setSubtitleStringSet:];
-[FI_TIconView subtitleFont];
-[FI_TIconView setSubtitleFont:];
-[FI_TIconView updateSubtitleFontForTitleFontChange];
-[FI_TIconView subtitleFontSize];
-[FI_TIconView _subtitleFontSize];
-[FI_TIconView subtitleFontColor];
-[FI_TIconView _subtitleFontColor];
-[FI_TIconView setSubtitleFontColor:];
-[FI_TIconView badgeImage];
-[FI_TIconView setBadgeImage:];
-[FI_TIconView vendorBadgeImage];
-[FI_TIconView setVendorBadgeImage:];
-[FI_TIconView tagColorIndexes];
-[FI_TIconView setTagColorIndexes:];
-[FI_TIconView gridSpacing];
-[FI_TIconView setGridSpacing:];
-[FI_TIconView isIconHidden];
-[FI_TIconView setIconHidden:];
-[FI_TIconView isTitleOnBottom];
-[FI_TIconView setTitleOnBottom:];
-[FI_TIconView isTitleEnabled];
-[FI_TIconView setTitleEnabled:];
-[FI_TIconView isSubtitleEnabled];
-[FI_TIconView setSubtitleEnabled:];
-[FI_TIconView isDimmed];
-[FI_TIconView isIconDimmed];
-[FI_TIconView setIconDimmed:];
-[FI_TIconView isTitleDimmed];
-[FI_TIconView setTitleDimmed:];
-[FI_TIconView isSelected];
-[FI_TIconView setSelected:];
-[FI_TIconView isSelectionBordered];
-[FI_TIconView setSelectionBordered:];
-[FI_TIconView isOverlappingTitle];
-[FI_TIconView setOverlappingTitle:];
-[FI_TIconView isDropTarget];
-[FI_TIconView setDropTarget:];
-[FI_TIconView isDragItem];
-[FI_TIconView setDragItem:];
-[FI_TIconView useActiveAppearance];
-[FI_TIconView setUseActiveAppearance:];
-[FI_TIconView isLTRLocalization];
-[FI_TIconView _titleViews];
-[FI_TIconView dragFlockingIconImage:];
-[FI_TIconView dragFlockingTitleImage:];
-[FI_TIconView iconFrame];
-[FI_TIconView _iconFrame];
-[FI_TIconView titleFrame];
-[FI_TIconView titleBubbleFrame];
-[FI_TIconView titleBubbleView];
-[FI_TIconView overlappingTitle:inCollectionView:];
-[FI_TIconView titleDraggingFrame];
-[FI_TIconView titleEditingFrame];
-[FI_TIconView mouseDown:];
-[FI_TIconView acceptsFirstMouse:];
-[FI_TIconView acceptsFirstResponder];
-[FI_TIconView _windowChangedKeyState];
-[FI_TIconView draggingEntered:];
-[FI_TIconView draggingUpdated:];
-[FI_TIconView draggingExited:];
-[FI_TIconView draggingEnded:];
-[FI_TIconView updateDraggingItemsForDrag:];
-[FI_TIconView prepareForDragOperation:];
-[FI_TIconView performDragOperation:];
-[FI_TIconView concludeDragOperation:];
-[FI_TIconView wantsPeriodicDraggingUpdates];
-[FI_TIconView _hitTestWithLocalPoint:];
-[FI_TIconView hitTest:];
-[FI_TIconView _hitTestInIconWithLocalPoint:];
-[FI_TIconView hitTestInIcon:];
-[FI_TIconView _hitTestInTextWithLocalPoint:];
-[FI_TIconView hitTestInText:];
-[FI_TIconView _hitTestInIconOrTextWithLocalPoint:];
-[FI_TIconView hitTestInIconOrText:];
-[FI_TIconView isIconOrTextInRect:];
-[FI_TIconView startIconTracking:options:userInfo:];
-[FI_TIconView stopIconTracking:];
-[FI_TIconView isIconTracking:];
-[FI_TIconView clearIconTracking];
-[FI_TIconView iconSelectionViewIsHidden];
-[FI_TIconView titleBubbleViewIsSelected];
-[FI_TIconView titleBubbleViewIsHidden];
-[FI_TIconView titleBubbleViewIsHiddenForLayout];
-[FI_TIconView subtitleFieldIsHidden];
-[FI_TIconView subtitleFieldIsHiddenForLayout];
-[FI_TIconView setInlineProgressStatus:cancelHandler:];
-[FI_TIconView updateInlineProgressViewCancelHandler:];
-[FI_TIconView updateInlineProgressView];
-[FI_TIconView updateInlineProgressBaselineLayout:];
-[FI_TIconView updateTitleFieldAttributes];
-[FI_TIconView titleFieldAttributesWithParagraphStyleHint:];
-[FI_TIconView updateSubtitleFieldAttributes];
-[FI_TIconView subtitleFieldAttributesWithParagraphStyleHint:];
-[FI_TIconView isAnimating];
-[FI_TIconView layout];
-[FI_TIconView layoutTitleAndSubtitleInBounds:iconViewFrame:];
-[FI_TIconView dirtyLayoutForIconSelectionViewIfNeeded];
-[FI_TIconView layoutIconSelectionView:];
-[FI_TIconView dirtyLayoutForTitleBubbleViewIfNeeded];
-[FI_TIconView configureTitleBubbleViewBeforeLayout];
-[FI_TIconView layoutTitleBubbleView:];
-[FI_TIconView dirtyLayoutForSubtitleBubbleViewIfNeeded];
-[FI_TIconView configureSubtitleFieldBeforeLayout];
-[FI_TIconView layoutSubtitleField:];
-[FI_TIconView dirtyLayoutIfNeededWithBadge:badgeImageView:];
-[FI_TIconView layoutBadgeImageView:];
-[FI_TIconView layoutVendorBadgeImageView:];
-[FI_TIconView isAccessibilityElement];
-[FI_TIconView accessibilityLabel];
-[FI_TIconView isAccessibilityEnabled];
-[FI_TIconView accessibilityFrame];
-[FI_TIconView accessibilityRole];
-[FI_TIconView accessibilityRoleDescription];
-[FI_TIconView accessibilityFilename];
-[FI_TIconView accessibilityHelp];
-[FI_TIconView accessibilityTitle];
-[FI_TIconView isAccessibilitySelected];
-[FI_TIconView accessibilityActionNames];
-[FI_TIconView accessibilityPerformAction:];
-[FI_TIconView accessibilityHitTest:];
-[FI_TIconView isEditing];
-[FI_TIconView setEditing:];
-[FI_TIconView isSpringBlinkingOff];
-[FI_TIconView setSpringBlinkingOff:];
-[FI_TIconView isTornDown];
-[FI_TIconView setTornDown:];

@end

@interface FI_TIconViewController : FI_TCollectionViewItem

/* class methods */
+[FI_TIconViewController itemIdentifier];

/* instance methods */
-[FI_TIconViewController loadView];
-[FI_TIconViewController iconView];
-[FI_TIconViewController iconViewNoLoad];
-[FI_TIconViewController setHighlightState:];
-[FI_TIconViewController setSelected:];
-[FI_TIconViewController updateHighlightedOrSelectedAppearance];
-[FI_TIconViewController _hasOpaquePartsInRect:];
-[FI_TIconViewController _titleViews];
-[FI_TIconViewController setUseActiveAppearance:];

@end

@interface FI_TIconViewSettings : NSObject {
    /* instance variables */
    {TNSRef<NSMutableDictionary, void>="fRef"@"NSMutableDictionary"} _settings;
    i _backgroundImageGenerationCount;
}

@property (T@"NSDictionary",R,&,D,N) settings;
@property (Td,D,N) iconSize;
@property (Td,D,N) textSize;
@property (Td,D,N) gridSpacing;
@property (T{CGPoint=dd},D,N) gridOffset;
@property (TB,D,N) labelOnBottom;
@property (TB,D,N) showItemInfo;
@property (TB,D,N) showIconPreview;
@property (Ti,D,N) sortBy;
@property (Ti,D,N) backgroundType;
@property (T@"NSColor",&,D,N) backgroundColor;
@property (T@"NSData",&,D,N) backgroundImageBookmark;
@property (T{CGPoint=dd},D,N) scrollPosition;

/* class methods */
+[FI_TIconViewSettings defaultSettingsForNewUser];
+[FI_TIconViewSettings settingsFromBrowserSettings:];
+[FI_TIconViewSettings settingsFromPList:];
+[FI_TIconViewSettings settingsFromViewOptions:];
+[FI_TIconViewSettings settingsForNode:];

/* instance methods */
-[FI_TIconViewSettings initWithIconBrowserSettings:];
-[FI_TIconViewSettings initWithPList:];
-[FI_TIconViewSettings checkNumberSettingForKey:lowValue:highValue:];
-[FI_TIconViewSettings checkIntegrity:];
-[FI_TIconViewSettings settings];
-[FI_TIconViewSettings setIconSize:];
-[FI_TIconViewSettings iconSize];
-[FI_TIconViewSettings setTextSize:];
-[FI_TIconViewSettings textSize];
-[FI_TIconViewSettings setGridSpacing:];
-[FI_TIconViewSettings gridSpacing];
-[FI_TIconViewSettings setGridOffset:];
-[FI_TIconViewSettings gridOffset];
-[FI_TIconViewSettings setLabelOnBottom:];
-[FI_TIconViewSettings labelOnBottom];
-[FI_TIconViewSettings setShowItemInfo:];
-[FI_TIconViewSettings showItemInfo];
-[FI_TIconViewSettings setShowIconPreview:];
-[FI_TIconViewSettings showIconPreview];
-[FI_TIconViewSettings setSortBy:];
-[FI_TIconViewSettings sortBy];
-[FI_TIconViewSettings setBackgroundType:];
-[FI_TIconViewSettings backgroundType];
-[FI_TIconViewSettings setBackgroundColorRed:green:blue:];
-[FI_TIconViewSettings setBackgroundColor:];
-[FI_TIconViewSettings backgroundColor];
-[FI_TIconViewSettings setBackgroundImageNode:];
-[FI_TIconViewSettings backgroundImageGenerationCount];
-[FI_TIconViewSettings backgroundImageAlias];
-[FI_TIconViewSettings setBackgroundImageAlias:];
-[FI_TIconViewSettings backgroundImageBookmark];
-[FI_TIconViewSettings setBackgroundImageBookmark:];
-[FI_TIconViewSettings setScrollPosition:];
-[FI_TIconViewSettings scrollPosition];
-[FI_TIconViewSettings isEquivalentTo:];

@end

@interface FI_TImageView : NSImageView {
    /* instance variables */
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _clickHandler;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _doubleClickHandler;
    B _doubleClickOnMouseUp;
    B _acceptsFirstMouse;
    B _delayWindowOrderingOnClickThrough;
    {TNSWeakPtr<NSObject<TDraggingSource>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDraggingSourceDelegate;
    {CGSize="width"d"height"d} _maxSize;
    {CGSize="width"d"height"d} _minSize;
    B _opaqueHitTestingEnabled;
}

@property (TB,D) rejectsMultiFileDrops;
@property (TB,V_acceptsFirstMouse) acceptsFirstMouse;
@property (TB,V_delayWindowOrderingOnClickThrough) delayWindowOrderingOnClickThrough;
@property (T@"NSObject<TDraggingSource>",W,D,N) draggingSourceDelegate;
@property (T{CGSize=dd},N,V_maxSize) maxSize;
@property (T{CGSize=dd},N,V_minSize) minSize;
@property (TB,GisOpaqueHitTestingEnabled,V_opaqueHitTestingEnabled) opaqueHitTestingEnabled;

/* instance methods */
-[FI_TImageView initWithCoder:];
-[FI_TImageView initWithFrame:];
-[FI_TImageView awakeFromNib];
-[FI_TImageView initCommon];
-[FI_TImageView awakeCommon];
-[FI_TImageView draggingSourceDelegate];
-[FI_TImageView setDraggingSourceDelegate:];
-[FI_TImageView viewWillMoveToWindow:];
-[FI_TImageView viewDidMoveToWindow];
-[FI_TImageView viewWillMoveToSuperview:];
-[FI_TImageView viewDidMoveToSuperview];
-[FI_TImageView viewDidChangeBackingProperties];
-[FI_TImageView setClickHandler:];
-[FI_TImageView setDoubleClickHandler:];
-[FI_TImageView setMaxSize:];
-[FI_TImageView setMinSize:];
-[FI_TImageView setFrameSize:];
-[FI_TImageView setBoundsSize:];
-[FI_TImageView hitTest:];
-[FI_TImageView _pointIsInsideView:];
-[FI_TImageView mouseDown:];
-[FI_TImageView mouseDragged:];
-[FI_TImageView mouseUp:];
-[FI_TImageView acceptsFirstMouse:];
-[FI_TImageView shouldDelayWindowOrderingForEvent:];
-[FI_TImageView setRejectsMultiFileDrops:];
-[FI_TImageView rejectsMultiFileDrops];
-[FI_TImageView setImage:];
-[FI_TImageView configureDropShadowWithOffset:size:alpha:];
-[FI_TImageView setAccessibilityElement:];
-[FI_TImageView acceptsFirstMouse];
-[FI_TImageView setAcceptsFirstMouse:];
-[FI_TImageView delayWindowOrderingOnClickThrough];
-[FI_TImageView setDelayWindowOrderingOnClickThrough:];
-[FI_TImageView maxSize];
-[FI_TImageView minSize];
-[FI_TImageView isOpaqueHitTestingEnabled];
-[FI_TImageView setOpaqueHitTestingEnabled:];

@end

@interface FI_TInlineCancelButtonLayer : FI_TLayer {
    /* instance variables */
    B _pressed;
}

@property (TB,N,V_pressed) pressed;

/* instance methods */
-[FI_TInlineCancelButtonLayer init];
-[FI_TInlineCancelButtonLayer initWithLayer:];
-[FI_TInlineCancelButtonLayer setPressed:];
-[FI_TInlineCancelButtonLayer drawInContext:];
-[FI_TInlineCancelButtonLayer pressed];

@end

@interface FI_TInlinePreviewData : NSObject <NSCopying> {
    /* instance variables */
    {TNSRef<NSDictionary, void>="fRef"@"NSDictionary"} _clientProperties;
    [4S] _contentRect;
}

/* instance methods */
-[FI_TInlinePreviewData init];
-[FI_TInlinePreviewData copyWithZone:];
-[FI_TInlinePreviewData contentRect];
-[FI_TInlinePreviewData setContentRect:];
-[FI_TInlinePreviewData clientProperties];
-[FI_TInlinePreviewData setClientProperties:];

@end

@interface FI_TInlineProgressBarLayer : FI_TLayer {
    /* instance variables */
    d _percentComplete;
    I _state;
    i _flatProgressVariant;
    B _selected;
    q _userInterfaceLayoutDirection;
}

@property (Td,V_percentComplete) percentComplete;
@property (TI,V_state) state;
@property (Ti,V_flatProgressVariant) flatProgressVariant;
@property (TB,V_selected) selected;
@property (Tq,V_userInterfaceLayoutDirection) userInterfaceLayoutDirection;

/* class methods */
+[FI_TInlineProgressBarLayer needsDisplayForKey:];

/* instance methods */
-[FI_TInlineProgressBarLayer initVariant:];
-[FI_TInlineProgressBarLayer initWithLayer:];
-[FI_TInlineProgressBarLayer setPercentCompleteAnimated:];
-[FI_TInlineProgressBarLayer drawInContext:];
-[FI_TInlineProgressBarLayer percentComplete];
-[FI_TInlineProgressBarLayer setPercentComplete:];
-[FI_TInlineProgressBarLayer state];
-[FI_TInlineProgressBarLayer setState:];
-[FI_TInlineProgressBarLayer flatProgressVariant];
-[FI_TInlineProgressBarLayer setFlatProgressVariant:];
-[FI_TInlineProgressBarLayer selected];
-[FI_TInlineProgressBarLayer setSelected:];
-[FI_TInlineProgressBarLayer userInterfaceLayoutDirection];
-[FI_TInlineProgressBarLayer setUserInterfaceLayoutDirection:];

@end

@interface FI_TInlineProgressBaseHostLayer : FI_TLayer <CAAnimationDelegate> {
    /* instance variables */
    {TNSRef<FI_TInlineProgressBarLayer, void>="fRef"@"FI_TInlineProgressBarLayer"} _progressLayer;
    Q _animationCount;
    B _cleanupWhenFinished;
    @"NSObject<CAAnimationDelegate>" _animationDelegate;
}

@property (Td,D,N) percentComplete;
@property (TI,D,N) state;
@property (T@"NSObject<CAAnimationDelegate>",W,N,V_animationDelegate) animationDelegate;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TInlineProgressBaseHostLayer initVariant:percentComplete:];
-[FI_TInlineProgressBaseHostLayer init];
-[FI_TInlineProgressBaseHostLayer initWithLayer:];
-[FI_TInlineProgressBaseHostLayer dealloc];
-[FI_TInlineProgressBaseHostLayer percentComplete];
-[FI_TInlineProgressBaseHostLayer setPercentComplete:animated:];
-[FI_TInlineProgressBaseHostLayer setPercentComplete:];
-[FI_TInlineProgressBaseHostLayer state];
-[FI_TInlineProgressBaseHostLayer setState:];
-[FI_TInlineProgressBaseHostLayer setProgressFrame:];
-[FI_TInlineProgressBaseHostLayer setSelected:];
-[FI_TInlineProgressBaseHostLayer completeAnimation];
-[FI_TInlineProgressBaseHostLayer animationDidStart:];
-[FI_TInlineProgressBaseHostLayer animationDidStop:finished:];
-[FI_TInlineProgressBaseHostLayer userInterfaceLayoutDirection];
-[FI_TInlineProgressBaseHostLayer setUserInterfaceLayoutDirection:];
-[FI_TInlineProgressBaseHostLayer animationDelegate];
-[FI_TInlineProgressBaseHostLayer setAnimationDelegate:];

@end

@interface FI_TInlineProgressController : NSObject

/* class methods */
+[FI_TInlineProgressController instance];

/* instance methods */
-[FI_TInlineProgressController progressStatusForNode:];
-[FI_TInlineProgressController copyProgressImageForNode:];

@end

@interface FI_TInlineProgressHostLayer : FI_TInlineProgressBaseHostLayer {
    /* instance variables */
    {TNSRef<FI_TInlineCancelButtonLayer, void>="fRef"@"FI_TInlineCancelButtonLayer"} _cancelLayer;
    {CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}} _iconFrame;
    d _baselineOffset;
}

@property (TB,D,N) canCancel;
@property (TB,D,N) cancelIsPressed;
@property (T{CGRect={CGPoint=dd}{CGSize=dd}},R,N,V_iconFrame) iconFrame;
@property (T{CGRect={CGPoint=dd}{CGSize=dd}},R,D,N) cancelFrame;
@property (Td,R,N,V_baselineOffset) baselineOffset;
@property (Tq,D) userInterfaceLayoutDirection;

/* instance methods */
-[FI_TInlineProgressHostLayer adjustCancelLayerFrame];
-[FI_TInlineProgressHostLayer addCancelLayer];
-[FI_TInlineProgressHostLayer removeCancelLayer];
-[FI_TInlineProgressHostLayer initWithCancel:initialPercentComplete:];
-[FI_TInlineProgressHostLayer init];
-[FI_TInlineProgressHostLayer initWithLayer:];
-[FI_TInlineProgressHostLayer cancelFrame];
-[FI_TInlineProgressHostLayer _setCancelFrame:];
-[FI_TInlineProgressHostLayer canCancel];
-[FI_TInlineProgressHostLayer setCanCancel:];
-[FI_TInlineProgressHostLayer cancelIsPressed];
-[FI_TInlineProgressHostLayer setCancelIsPressed:];
-[FI_TInlineProgressHostLayer setIconFrame:baselineOffset:];
-[FI_TInlineProgressHostLayer hitTestCancelLayer:];
-[FI_TInlineProgressHostLayer iconFrame];
-[FI_TInlineProgressHostLayer baselineOffset];

@end

@interface FI_TInlineProgressView : FI_TUpdateLayerView <NSAccessibilityProgressIndicator> {
    /* instance variables */
    B _dimmed;
    {TNSRef<FI_TPieChartProgressLayer, void>="fRef"@"FI_TPieChartProgressLayer"} _pieChartLayer;
    {TNSRef<NSImageView, void>="fRef"@"NSImageView"} _templateImageView;
}

@property (TB,N,GisDimmed,V_dimmed) dimmed;
@property (Td,D,N) progress;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TInlineProgressView initCommon];
-[FI_TInlineProgressView layout];
-[FI_TInlineProgressView intrinsicContentSize];
-[FI_TInlineProgressView viewDidChangeBackingProperties];
-[FI_TInlineProgressView updateLayer];
-[FI_TInlineProgressView setProgress:];
-[FI_TInlineProgressView progress];
-[FI_TInlineProgressView setDimmed:];
-[FI_TInlineProgressView setProgressDidCompleteHandler:];
-[FI_TInlineProgressView isProgressAnimationCompleted];
-[FI_TInlineProgressView accessibilityValue];
-[FI_TInlineProgressView accessibilityMinValue];
-[FI_TInlineProgressView accessibilityMaxValue];
-[FI_TInlineProgressView isDimmed];

@end

@interface FI_TInternalCloudProgressObserver : NSObject {
    /* instance variables */
    {TNSWeakPtr<FI_TICloudProgressObserver, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _observer;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _localizedDescriptionObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _localizedAdditionalDescriptionObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _fractionCompletedObserver;
    {TNSWeakPtr<NSProgress, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _progress;
}

@property (T@"FI_TICloudProgressObserver",R,W,D,N) observer;

/* instance methods */
-[FI_TInternalCloudProgressObserver initWithObserver:];
-[FI_TInternalCloudProgressObserver aboutToTearDown];
-[FI_TInternalCloudProgressObserver observer];
-[FI_TInternalCloudProgressObserver progresses];
-[FI_TInternalCloudProgressObserver progressStarting:];
-[FI_TInternalCloudProgressObserver fractionCompletedChanged:];
-[FI_TInternalCloudProgressObserver progressEnded:];

@end

@interface FI_TKeyValueObserverGlue : NSObject {
    /* instance variables */
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _functor;
    {function<void (NSDictionary<NSString *,NSObject *> *)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void (NSDictionary<NSString *,NSObject *> *)>}} _functorWithChange;
    {unordered_set<NSObject *__unsafe_unretained, std::__1::hash<NSObject *__unsafe_unretained>, std::__1::equal_to<NSObject *__unsafe_unretained>, std::__1::allocator<NSObject *__unsafe_unretained> >="__table_"{__hash_table<NSObject *__unsafe_unretained, std::__1::hash<NSObject *__unsafe_unretained>, std::__1::equal_to<NSObject *__unsafe_unretained>, std::__1::allocator<NSObject *__unsafe_unretained> >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<NSObject *__unsafe_unretained, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<NSObject *__unsafe_unretained, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<NSObject *__unsafe_unretained, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<NSObject *__unsafe_unretained, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<NSObject *__unsafe_unretained, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<NSObject *__unsafe_unretained, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<NSObject *__unsafe_unretained, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<NSObject *__unsafe_unretained, void *> *>, std::__1::allocator<std::__1::__hash_node<NSObject *__unsafe_unretained, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<NSObject *__unsafe_unretained, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<NSObject *__unsafe_unretained, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::hash<NSObject *__unsafe_unretained> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::equal_to<NSObject *__unsafe_unretained> >="__value_"f}}} _observedObjects;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _observedKeyPath;
}

/* instance methods */
-[FI_TKeyValueObserverGlue initWithFunctor:observedObjects:observedKeyPath:];
-[FI_TKeyValueObserverGlue initWithFunctorWithChange:observedObjects:observedKeyPath:];
-[FI_TKeyValueObserverGlue initCommon:observedKeyPath:];
-[FI_TKeyValueObserverGlue observeValueForKeyPath:ofObject:change:context:];

@end

@interface FI_TKindAndSizePropertyValueExtractor : FI_IPropertyValueExtractor {
    /* instance variables */
    {TNSRef<FI_IPropertyValueExtractor, void>="fRef"@"FI_IPropertyValueExtractor"} _kindExtractor;
    {TNSRef<FI_IPropertyValueExtractor, void>="fRef"@"FI_IPropertyValueExtractor"} _sizeExtractor;
}

/* instance methods */
-[FI_TKindAndSizePropertyValueExtractor init];
-[FI_TKindAndSizePropertyValueExtractor isApplicableToNodes:];
-[FI_TKindAndSizePropertyValueExtractor prefetchValueOnSecondaryThread:cancelled:];
-[FI_TKindAndSizePropertyValueExtractor extractValueFromNodes:];
-[FI_TKindAndSizePropertyValueExtractor flush];
-[FI_TKindAndSizePropertyValueExtractor needsUpdateForProperty:];
-[FI_TKindAndSizePropertyValueExtractor defaultValue];

@end

@interface FI_TKindFormatter : NSFormatter {
    /* instance variables */
    d _width;
    {TNSRef<NSDictionary, void>="fRef"@"NSDictionary"} _stringAttributes;
    {unordered_map<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> >, TStringCaseInsensitiveHash, TStringCaseInsensitiveCompare, std::__1::allocator<std::__1::pair<const TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > > > >="__table_"{__hash_table<std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, std::__1::__unordered_map_hasher<TString, std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, TStringCaseInsensitiveHash, true>, std::__1::__unordered_map_equal<TString, std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, TStringCaseInsensitiveCompare, true>, std::__1::allocator<std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > > > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TString, std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, TStringCaseInsensitiveHash, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TString, std::__1::__hash_value_type<TString, std::__1::vector<TruncationTableElement, std::__1::allocator<TruncationTableElement> > >, TStringCaseInsensitiveCompare, true> >="__value_"f}}} _truncationTables;
}

/* class methods */
+[FI_TKindFormatter sharedFormatter];

/* instance methods */
-[FI_TKindFormatter init];
-[FI_TKindFormatter measureTemplate:forAttributes:];
-[FI_TKindFormatter setWidth:forAttributes:];
-[FI_TKindFormatter kindStringSetForFullKindString:];
-[FI_TKindFormatter stringForObjectValue:];

@end

@interface FI_TLabelView : NSLabelView

/* class methods */
+[FI_TLabelView cellClass];
+[FI_TLabelView sizeWithImagePosition:];
+[FI_TLabelView colorNames];

/* instance methods */
-[FI_TLabelView setEnabled:];
-[FI_TLabelView setSelectedFavoriteTags:];
-[FI_TLabelView selectedFavoriteTags];
-[FI_TLabelView labelCell];
-[FI_TLabelView favoriteValue];
-[FI_TLabelView setWhichFavoriteTagsWillRemove:];
-[FI_TLabelView whichFavoriteTagsWillRemove];
-[FI_TLabelView setForApplyingFavoriteTags:];

@end

@interface FI_TLabelViewCell : NSLabelViewCell {
    /* instance variables */
    Q _whichFavoriteTagsWillRemove;
    B _forApplyingFavoriteTags;
    q _observableHoveredPart;
}

@property (TQ,N,V_whichFavoriteTagsWillRemove) whichFavoriteTagsWillRemove;
@property (TB,N,V_forApplyingFavoriteTags) forApplyingFavoriteTags;
@property (Tq,N,V_observableHoveredPart) observableHoveredPart;

/* instance methods */
-[FI_TLabelViewCell favoriteValue];
-[FI_TLabelViewCell setSelectedFavoriteTags:];
-[FI_TLabelViewCell selectedFavoriteTags];
-[FI_TLabelViewCell _partAtPoint:inFrame:];
-[FI_TLabelViewCell partWillRemoveATag:];
-[FI_TLabelViewCell _nameForLabelPart:];
-[FI_TLabelViewCell _labelAttributes];
-[FI_TLabelViewCell _boundsForLabel:withFrame:];
-[FI_TLabelViewCell part:boundsWithFrame:];
-[FI_TLabelViewCell _drawPart:withFrame:];
-[FI_TLabelViewCell whichFavoriteTagsWillRemove];
-[FI_TLabelViewCell setWhichFavoriteTagsWillRemove:];
-[FI_TLabelViewCell forApplyingFavoriteTags];
-[FI_TLabelViewCell setForApplyingFavoriteTags:];
-[FI_TLabelViewCell observableHoveredPart];
-[FI_TLabelViewCell setObservableHoveredPart:];

@end

@interface FI_TLabelViewForMenu : FI_TLabelView {
    /* instance variables */
    i _validationCount;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _hoveredPartBinder;
    {TNSRef<NSTrackingArea, void>="fRef"@"NSTrackingArea"} _trackingArea;
    q _hoveredPart;
    @"FI_TFakeTagsMenuItemView" _fakeTagsMenuItem;
}

@property (T@"FI_TFakeTagsMenuItemView",W,N,V_fakeTagsMenuItem) fakeTagsMenuItem;
@property (Tq,N,V_hoveredPart) hoveredPart;

/* class methods */
+[FI_TLabelViewForMenu labelViewForMenu:];
+[FI_TLabelViewForMenu labelViewFromMenuItem:];
+[FI_TLabelViewForMenu titleFieldFromMenuItem:];

/* instance methods */
-[FI_TLabelViewForMenu viewWillMoveToWindow:];
-[FI_TLabelViewForMenu viewDidMoveToWindow];
-[FI_TLabelViewForMenu updateTrackingAreas];
-[FI_TLabelViewForMenu mouseEntered:];
-[FI_TLabelViewForMenu mouseExited:];
-[FI_TLabelViewForMenu setHoveredPart:];
-[FI_TLabelViewForMenu bumpValidationCount];
-[FI_TLabelViewForMenu validationCount];
-[FI_TLabelViewForMenu dealloc];
-[FI_TLabelViewForMenu setForApplyingFavoriteTags:];
-[FI_TLabelViewForMenu favoriteTagWillRemove:];
-[FI_TLabelViewForMenu gumdropFavoriteTagChosenInMenu:];
-[FI_TLabelViewForMenu gumdropValueChangedInMenu:];
-[FI_TLabelViewForMenu hoveredPart];
-[FI_TLabelViewForMenu fakeTagsMenuItem];
-[FI_TLabelViewForMenu setFakeTagsMenuItem:];

@end

@interface FI_TLayer : CALayer

/* instance methods */
-[FI_TLayer updateContentsScale:forSublayer:];
-[FI_TLayer setContentsScale:];
-[FI_TLayer setNeedsDisplayInRect:];
-[FI_TLayer addSublayer:];
-[FI_TLayer insertSublayer:atIndex:];
-[FI_TLayer insertSublayer:below:];
-[FI_TLayer insertSublayer:above:];
-[FI_TLayer replaceSublayer:with:];

@end

@interface FI_TListBaseCellView : NSTableCellView {
    /* instance variables */
    B _dimmed;
    i _mainProperty;
    B _inBatchUpdate;
    {TNSRef<FI_TListTextField, void>="fRef"@"FI_TListTextField"} _titleTextField;
}

@property (TB,N,GisDimmed,V_dimmed) dimmed;
@property (T@"NSFont",C,D,N) titleFont;
@property (Ti,N,V_mainProperty) mainProperty;
@property (TB,N,GisInBatchUpdate,V_inBatchUpdate) inBatchUpdate;

/* instance methods */
-[FI_TListBaseCellView init];
-[FI_TListBaseCellView setTitleFont:];
-[FI_TListBaseCellView titleFont];
-[FI_TListBaseCellView setTitleNeedsDisplay];
-[FI_TListBaseCellView setDimmed:];
-[FI_TListBaseCellView idealSize];
-[FI_TListBaseCellView isDimmed];
-[FI_TListBaseCellView mainProperty];
-[FI_TListBaseCellView setMainProperty:];
-[FI_TListBaseCellView isInBatchUpdate];
-[FI_TListBaseCellView setInBatchUpdate:];

@end

@interface FI_TListCellView : FI_TListBaseCellView

/* instance methods */
-[FI_TListCellView initWithFrame:];
-[FI_TListCellView setTitleStr:];
-[FI_TListCellView setTitleAlignment:];
-[FI_TListCellView setTitleObject:];
-[FI_TListCellView setTitleSharedBestFitFormatterSelector:];
-[FI_TListCellView setTitleStringSet:];

@end

@interface FI_TListHeaderCellView : NSTableCellView {
    /* instance variables */
    {TNSRef<FI_TImageView, void>="fRef"@"FI_TImageView"} _tagImageView;
    {TNSRef<FI_TImageView, void>="fRef"@"FI_TImageView"} _titleImageView;
    {TNSRef<FI_TUpdateLayerView, void>="fRef"@"FI_TUpdateLayerView"} _rightSeparatorView;
    {TNSRef<FI_TUpdateLayerView, void>="fRef"@"FI_TUpdateLayerView"} _leftSeparatorView;
    d _rightTextMargin;
    d _leftTextMargin;
    B _isSortAscending;
    B _isDragging;
    B _isPressed;
    B _isNextCellViewPressed;
    B _isInFloatingHeader;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _textFieldStringValueObserver;
    {CGSize="width"d"height"d} _titlePreferredSize;
}

@property (Td,N,V_rightTextMargin) rightTextMargin;
@property (Td,N,V_leftTextMargin) leftTextMargin;
@property (TB,D,N,GisSeparatorHidden) separatorHidden;
@property (TB,D,N,GisSortTriangleHidden) sortTriangleHidden;
@property (TB,N,GisSortAscending,V_isSortAscending) sortAscending;
@property (TB,N,GisDragging,V_isDragging) dragging;
@property (TB,N,GisPressed,V_isPressed) pressed;
@property (TB,N,GisNextCellViewPressed,V_isNextCellViewPressed) nextCellViewPressed;
@property (TB,N,GisInFloatingHeader,V_isInFloatingHeader) inFloatingHeader;
@property (T{CGSize=dd},N,V_titlePreferredSize) titlePreferredSize;

/* instance methods */
-[FI_TListHeaderCellView initWithFrame:];
-[FI_TListHeaderCellView dealloc];
-[FI_TListHeaderCellView cloneFrom:];
-[FI_TListHeaderCellView setRightTextMargin:];
-[FI_TListHeaderCellView setLeftTextMargin:];
-[FI_TListHeaderCellView setTagImage:];
-[FI_TListHeaderCellView setTitleImage:];
-[FI_TListHeaderCellView setTitlePreferredSize:];
-[FI_TListHeaderCellView sortTriangleView];
-[FI_TListHeaderCellView isSortTriangleHidden];
-[FI_TListHeaderCellView setSortTriangleHidden:];
-[FI_TListHeaderCellView setSortAscending:];
-[FI_TListHeaderCellView isSeparatorHidden];
-[FI_TListHeaderCellView setSeparatorHidden:];
-[FI_TListHeaderCellView setDragging:];
-[FI_TListHeaderCellView setPressed:];
-[FI_TListHeaderCellView setNextCellViewPressed:];
-[FI_TListHeaderCellView setInFloatingHeader:];
-[FI_TListHeaderCellView hitTestInSeparator:];
-[FI_TListHeaderCellView updateLayer];
-[FI_TListHeaderCellView layout];
-[FI_TListHeaderCellView rightTextMargin];
-[FI_TListHeaderCellView leftTextMargin];
-[FI_TListHeaderCellView isSortAscending];
-[FI_TListHeaderCellView isDragging];
-[FI_TListHeaderCellView isPressed];
-[FI_TListHeaderCellView isNextCellViewPressed];
-[FI_TListHeaderCellView isInFloatingHeader];
-[FI_TListHeaderCellView titlePreferredSize];

@end

@interface FI_TListHeaderRowView : NSTableRowView {
    /* instance variables */
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _node;
    q _columnBeingDragged;
    {TNSRef<FI_TListHeaderCellView, void>="fRef"@"FI_TListHeaderCellView"} _cellViewForDrag;
    {TNSRef<NSMutableArray, void>="fRef"@"NSMutableArray"} _cellViews;
    q _sortColumnIndex;
    B _isSortAscending;
    {TNSRef<NSTrackingArea, void>="fRef"@"NSTrackingArea"} _headerTrackingArea;
    B _isCursorOverDivider;
    {TNSWeakPtr<NSObject<TListHeaderRowViewDelegate>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
}

@property (T@"NSObject<TListHeaderRowViewDelegate>",R,W,D,N) delegate;
@property (Tq,N,V_sortColumnIndex) sortColumnIndex;
@property (TB,N,GisSortAscending,V_isSortAscending) sortAscending;

/* instance methods */
-[FI_TListHeaderRowView initWithFrame:delegate:];
-[FI_TListHeaderRowView initAsGroupHeader:node:delegate:];
-[FI_TListHeaderRowView dealloc];
-[FI_TListHeaderRowView delegate];
-[FI_TListHeaderRowView setDelegate:];
-[FI_TListHeaderRowView setSortColumnIndex:];
-[FI_TListHeaderRowView setSortAscending:];
-[FI_TListHeaderRowView setNode:];
-[FI_TListHeaderRowView isGroupHeader];
-[FI_TListHeaderRowView updateNextFloatingHeader];
-[FI_TListHeaderRowView setFrameOrigin:];
-[FI_TListHeaderRowView setFloating:];
-[FI_TListHeaderRowView firstRowViewIfAvailable];
-[FI_TListHeaderRowView updateCellViews];
-[FI_TListHeaderRowView performLayout];
-[FI_TListHeaderRowView layout];
-[FI_TListHeaderRowView performUpdateLayer];
-[FI_TListHeaderRowView updateLayer];
-[FI_TListHeaderRowView mouseInDivider:];
-[FI_TListHeaderRowView columnForDivider:];
-[FI_TListHeaderRowView updateCursor:];
-[FI_TListHeaderRowView mouseEntered:];
-[FI_TListHeaderRowView mouseExited:];
-[FI_TListHeaderRowView mouseMoved:];
-[FI_TListHeaderRowView handleMouseDown:];
-[FI_TListHeaderRowView mouseDown:];
-[FI_TListHeaderRowView rightMouseDown:];
-[FI_TListHeaderRowView setNeedsDisplayForColumn:draggedDelta:];
-[FI_TListHeaderRowView sortColumnIndex];
-[FI_TListHeaderRowView isSortAscending];

@end

@interface FI_TListNameCellView : FI_TListBaseCellView <TICloudBadgeButtonContainer, TInlineProgressViewContainer> {
    /* instance variables */
    {TNSRef<FI_TBasicImageView, void>="fRef"@"FI_TBasicImageView"} _iconImageView;
    {TNSRef<NSLayoutConstraint, void>="fRef"@"NSLayoutConstraint"} _iconImageViewWidthConstraint;
    {TNSRef<NSLayoutConstraint, void>="fRef"@"NSLayoutConstraint"} _iconImageViewTrailingConstraint;
    {TNSRef<FI_TListNameSubtitleTextField, void>="fRef"@"FI_TListNameSubtitleTextField"} _subtitleTextField;
    @"NSLayoutGuide" _subtitleTextFieldLayoutGuide;
    @"NSLayoutConstraint" _subtitleLayoutGuideLeadingFixedConstraint;
    @"NSLayoutConstraint" _subtitleLayoutGuideLeadingFlexibleConstraint;
    @"NSLayoutConstraint" _subtitleLayoutGuideTrailingFlexibleConstraint;
    @"NSLayoutConstraint" _subtitleLayoutGuideTrailingFixedConstraint;
    @"FI_TButton" _ejectButton;
    @"NSLayoutConstraint" _ejectButtonTrailingConstraint;
    {TNSRef<NSImageView, void>="fRef"@"NSImageView"} _screenTimeImageView;
    @"NSLayoutConstraint" _screenTimeTrailingConstraint;
    @"NSLayoutConstraint" _screenTimeSpacingConstraintOnMaster;
    {TNSRef<FI_TTagsImageView, void>="fRef"@"FI_TTagsImageView"} _tagsImageView;
    @"NSLayoutConstraint" _tagsTrailingConstraint;
    @"NSLayoutConstraint" _tagsSpacingConstraintOnMaster;
    {TNSRef<FI_TBasicImageView, void>="fRef"@"FI_TBasicImageView"} _vendorBadgeImageView;
    @"NSLayoutConstraint" _vendorBadgeTrailingConstraint;
    @"NSLayoutConstraint" _vendorBadgeSpacingConstraintOnMaster;
    {TNSRef<FI_TICloudBadgeButton, void>="fRef"@"FI_TICloudBadgeButton"} _syncBadgeImageButton;
    @"NSLayoutConstraint" _syncBadgeSpacingConstraintOnMaster;
    {TNSRef<FI_TInlineProgressView, void>="fRef"@"FI_TInlineProgressView"} _progressView;
    {TICloudStateCoordinator="fBRBadgePrevious"i"fBRBadgeCurrent"i"fProgressStatus"{TNodeProgressStatus="fIcon"{TIconRef="fIconRef"{TRef<OpaqueIconRef *, TRetainReleasePolicy<IconRef> >="fRef"^{OpaqueIconRef}}}"fOperationState"I"fPercentageDone"f"fOperationType"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fCancellable"B"fCancelled"B"fPausable"B"fUserDownload"B"fImage"{TNSRef<NSImage, void>="fRef"@"NSImage"}"fDownloadPercentageDone"f"fDownloadTotalSize"q"fDownloadCompletedSize"q"fUploadPercentageDone"f"fUploadTotalSize"q"fUploadCompletedSize"q}"incrementalProgress"d} _iCloudStateCoordinator;
    @"NSLayoutConstraint" _progressViewSpacingConstraintOnMaster;
    @"NSLayoutGuide" _masterLayoutGuide;
}

@property (T@"NSObject<TListNameFieldDelegate>",W,D,N) lnfDelegate;
@property (T@"NSLayoutGuide",&,N,V_masterLayoutGuide) masterLayoutGuide;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TListNameCellView contentInsets];
+[FI_TListNameCellView interItemSpacing];

/* instance methods */
-[FI_TListNameCellView initWithFrame:];
-[FI_TListNameCellView prepareForReuse];
-[FI_TListNameCellView idealSize];
-[FI_TListNameCellView layout];
-[FI_TListNameCellView iconImageView];
-[FI_TListNameCellView setIconSize:];
-[FI_TListNameCellView iconSize];
-[FI_TListNameCellView setIconImage:];
-[FI_TListNameCellView setTitleStr:];
-[FI_TListNameCellView setTitleFont:];
-[FI_TListNameCellView nameTextField];
-[FI_TListNameCellView lnfDelegate];
-[FI_TListNameCellView setLnfDelegate:];
-[FI_TListNameCellView setTitleHidden:];
-[FI_TListNameCellView setTitleShouldEdit:];
-[FI_TListNameCellView createTitleImage];
-[FI_TListNameCellView titleFrame];
-[FI_TListNameCellView titleEditorMaxFrame];
-[FI_TListNameCellView hitTestInTitle:];
-[FI_TListNameCellView titleAlignment];
-[FI_TListNameCellView titleCell];
-[FI_TListNameCellView setSubtitleStringSet:isTrailingAligned:];
-[FI_TListNameCellView setEjectButtonFunc:];
-[FI_TListNameCellView setScreenTimeBadge:toolTip:];
-[FI_TListNameCellView setTags:];
-[FI_TListNameCellView setVendorBadge:toolTip:];
-[FI_TListNameCellView setICloudBadge:toolTip:clickHandler:];
-[FI_TListNameCellView masterLayoutGuideFrameDidChange];
-[FI_TListNameCellView setProgressStatus:];
-[FI_TListNameCellView updateProgressView];
-[FI_TListNameCellView setDimmed:];
-[FI_TListNameCellView setIconDimmed:];
-[FI_TListNameCellView masterLayoutGuide];
-[FI_TListNameCellView setMasterLayoutGuide:];

@end

@interface FI_TListNameField : FI_TListTextField {
    /* instance variables */
    {TNSWeakPtr<NSObject<TListNameFieldDelegate>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakLNFDelegate;
    B _becomingFirstResponder;
    B _shouldEdit;
    d _maxWidthAvailable;
}

@property (T@"NSObject<TListNameFieldDelegate>",W,D,N) lnfDelegate;
@property (TB,N,V_becomingFirstResponder) becomingFirstResponder;
@property (TB,N,V_shouldEdit) shouldEdit;
@property (Td,N,V_maxWidthAvailable) maxWidthAvailable;

/* class methods */
+[FI_TListNameField cellClass];

/* instance methods */
-[FI_TListNameField initCommon];
-[FI_TListNameField lnfDelegate];
-[FI_TListNameField setLnfDelegate:];
-[FI_TListNameField acceptsFirstResponder];
-[FI_TListNameField becomeFirstResponder];
-[FI_TListNameField updateTextColor];
-[FI_TListNameField editorViewMaxFrame];
-[FI_TListNameField isLTRLocalization];
-[FI_TListNameField intrinsicContentSize];
-[FI_TListNameField becomingFirstResponder];
-[FI_TListNameField setBecomingFirstResponder:];
-[FI_TListNameField shouldEdit];
-[FI_TListNameField setShouldEdit:];
-[FI_TListNameField maxWidthAvailable];
-[FI_TListNameField setMaxWidthAvailable:];

@end

@interface FI_TListNameFieldCell : FI_TTextCell

/* instance methods */
-[FI_TListNameFieldCell accessibilityIsAttributeSettable:];
-[FI_TListNameFieldCell accessibilityAttributeNames];
-[FI_TListNameFieldCell accessibilityAttributeValue:];
-[FI_TListNameFieldCell isSelected];
-[FI_TListNameFieldCell _accessibilityUseConvenienceAPI];
-[FI_TListNameFieldCell accessibilityActionNames];
-[FI_TListNameFieldCell accessibilityActionDescription:];
-[FI_TListNameFieldCell accessibilityPerformAction:];

@end

@interface FI_TListNameSubtitleTextField : FI_TListTextField {
    /* instance variables */
    {TNSRef<NSLayoutConstraint, void>="fRef"@"NSLayoutConstraint"} _minWidthConstraint;
}

/* instance methods */
-[FI_TListNameSubtitleTextField initCommon];
-[FI_TListNameSubtitleTextField setFont:];
-[FI_TListNameSubtitleTextField setStringSet:extraContentInsets:];
-[FI_TListNameSubtitleTextField updateTextColor];

@end

@interface FI_TListRowView : NSTableRowView {
    /* instance variables */
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _node;
    {TNSWeakPtr<NSObject<TListRowViewDelegate>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
    B _iconDimmed;
    B _textDimmed;
}

@property (T{TFENode=^{OpaqueNodeRef}},N,V_node) node;
@property (T@"NSObject<TListRowViewDelegate>",W,D,N) delegate;
@property (TB,N,GisIconDimmed,V_iconDimmed) iconDimmed;
@property (TB,N,GisTextDimmed,V_textDimmed) textDimmed;

/* instance methods */
-[FI_TListRowView dealloc];
-[FI_TListRowView prepareForReuse];
-[FI_TListRowView delegate];
-[FI_TListRowView setDelegate:];
-[FI_TListRowView setNode:];
-[FI_TListRowView didAddSubview:];
-[FI_TListRowView setIconDimmed:];
-[FI_TListRowView setTextDimmed:];
-[FI_TListRowView openNode];
-[FI_TListRowView node];
-[FI_TListRowView isIconDimmed];
-[FI_TListRowView isTextDimmed];

@end

@interface FI_TListScrollView : NSScrollView

/* class methods */
+[FI_TListScrollView isCompatibleWithResponsiveScrolling];

@end

@interface FI_TListScroller : NSScroller

/* class methods */
+[FI_TListScroller isCompatibleWithOverlayScrollers];
+[FI_TListScroller isCompatibleWithResponsiveScrolling];

@end

@interface FI_TListSizeCellView : FI_TListBaseCellView {
    /* instance variables */
    {TNSRef<NSNumber, void>="fRef"@"NSNumber"} _nodeSize;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _progressStatus;
}

/* instance methods */
-[FI_TListSizeCellView initWithFrame:];
-[FI_TListSizeCellView setNodeSize:];
-[FI_TListSizeCellView setTitleFont:];
-[FI_TListSizeCellView updateTitleTextField];
-[FI_TListSizeCellView setProgressStatus:];
-[FI_TListSizeCellView setTitleStr:];

@end

@interface FI_TListTableColumn : NSTableColumn {
    /* instance variables */
    B _isSortColumn;
    i _mainProperty;
}

@property (TB,N,V_isSortColumn) isSortColumn;
@property (Ti,N,V_mainProperty) mainProperty;

/* instance methods */
-[FI_TListTableColumn copyColumn];
-[FI_TListTableColumn initWithIdentifier:];
-[FI_TListTableColumn awakeFromNib];
-[FI_TListTableColumn setIdentifier:];
-[FI_TListTableColumn isSortColumn];
-[FI_TListTableColumn setIsSortColumn:];
-[FI_TListTableColumn mainProperty];
-[FI_TListTableColumn setMainProperty:];

@end

@interface FI_TListTextField : FI_TTextField {
    /* instance variables */
    B _dimmed;
}

@property (TB,N,GisDimmed,V_dimmed) dimmed;

/* instance methods */
-[FI_TListTextField initCommon];
-[FI_TListTextField updateTextColor];
-[FI_TListTextField setDimmed:];
-[FI_TListTextField _windowChangedKeyState];
-[FI_TListTextField isDimmed];

@end

@interface FI_TListView : NSOutlineView {
    /* instance variables */
    {unordered_map<TFENode, TFENodeOrderedSet, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TFENodeOrderedSet> > >="__table_"{__hash_table<std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, std::__1::hash<TFENode>, true>, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, std::__1::equal_to<TFENode>, true>, std::__1::allocator<std::__1::__hash_value_type<TFENode, TFENodeOrderedSet> > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, std::__1::hash<TFENode>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, TFENodeOrderedSet>, std::__1::equal_to<TFENode>, true> >="__value_"f}}} _parentToChildrenInTableMap;
    B _itemHitOnMouseDown;
    {TNSRef<FI_TTableViewShrinkToFitController, void>="fRef"@"FI_TTableViewShrinkToFitController"} _stfController;
    {TNSRef<NSTrackingArea, void>="fRef"@"NSTrackingArea"} _headerTrackingArea;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _currentDropNode;
    q _disabledTrackingRow;
    B _shouldAutoResizeColumns;
    B _visibleRectGreaterThanLastColumn;
    q _lastVisibleColumnIndex;
    {TNSRef<FI_TBrowserImmediateActionGestureRecognizerDelegate, void>="fRef"@"FI_TBrowserImmediateActionGestureRecognizerDelegate"} _immediateActionGestureRecognizerDelegate;
    {TNSRef<NSImmediateActionGestureRecognizer, void>="fRef"@"NSImmediateActionGestureRecognizer"} _quickLookImmediateActionGestureRecognizer;
    {TNSRef<NSImmediateActionGestureRecognizer, void>="fRef"@"NSImmediateActionGestureRecognizer"} _renameImmediateActionGestureRecognizer;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _clipViewBoundsChangedObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _delegateTornDownObserver;
}

@property (T@"NSObject<TListViewDelegate>",W,D) delegate;
@property (T@"NSObject<TableView_Common_Delegate>",R,W) tvcDelegate;
@property (T{TFENode=^{OpaqueNodeRef}},N,V_currentDropNode) currentDropNode;
@property (Tq,V_disabledTrackingRow) disabledTrackingRow;

/* class methods */
+[FI_TListView isCompatibleWithResponsiveScrolling];

/* instance methods */
-[FI_TListView initCommon];
-[FI_TListView init];
-[FI_TListView initWithCoder:];
-[FI_TListView wantsUpdateLayer];
-[FI_TListView _canUseUpdatedIdentation];
-[FI_TListView dealloc];
-[FI_TListView isLTRLocalization];
-[FI_TListView moveColumn:toColumn:];
-[FI_TListView _setNeedsDisplayForColumn:draggedDelta:];
-[FI_TListView _sizeToFitForUserColumnResizeWithOriginalWidths:];
-[FI_TListView viewWillMoveToWindow:];
-[FI_TListView viewDidMoveToWindow];
-[FI_TListView viewWillMoveToSuperview:];
-[FI_TListView viewDidMoveToSuperview];
-[FI_TListView viewDidChangeBackingProperties];
-[FI_TListView _supportsTrackingAreasForCells];
-[FI_TListView delegate];
-[FI_TListView setDelegate:];
-[FI_TListView tvcDelegate];
-[FI_TListView shouldDelayWindowOrderingForEvent:];
-[FI_TListView acceptsFirstResponder];
-[FI_TListView acceptsFirstMouse:];
-[FI_TListView handleUnicodeTextInput:atTime:];
-[FI_TListView disabledTrackingRow];
-[FI_TListView setDisabledTrackingRow:];
-[FI_TListView _trackDisabledClickWithEvent:];
-[FI_TListView commonMouseDownAndEarlyReturn:];
-[FI_TListView mouseDragged:];
-[FI_TListView _typeSelectInterpretKeyEvent:];
-[FI_TListView mouseDown:];
-[FI_TListView hitTestForEvent:row:];
-[FI_TListView _hitTestForEvent:atColumn:row:];
-[FI_TListView quickLookWithEvent:];
-[FI_TListView menuForEvent:];
-[FI_TListView cursorUpdate:];
-[FI_TListView lastVisibleColumnIndex];
-[FI_TListView _autoresizeToFit];
-[FI_TListView viewWillStartLiveResize];
-[FI_TListView viewDidEndLiveResize];
-[FI_TListView reloadData];
-[FI_TListView reloadItem:reloadChildren:];
-[FI_TListView insertNodes:atIndexes:inParent:withAnimation:];
-[FI_TListView removeNodes:atIndexes:inParent:withAnimation:];
-[FI_TListView moveNode:fromIndex:inParent:toIndex:inParent:];
-[FI_TListView nodeAtChildIndex:inParent:];
-[FI_TListView childIndexForNode:];
-[FI_TListView listTableColumnWithColumnProperty:];
-[FI_TListView columnIndexWithColumnProperty:];
-[FI_TListView listRowViewAtRow:makeIfNecessary:];
-[FI_TListView baseCellViewForColumnProperty:row:];
-[FI_TListView cellViewForColumnProperty:row:];
-[FI_TListView nameCellViewAtRow:];
-[FI_TListView enumerateAvailableBaseCellViewsUsingBlock:];
-[FI_TListView _wantsLiveResizeToUseCachedImage];
-[FI_TListView _canUseWhiteDisclosureTriangles];
-[FI_TListView inputContext];
-[FI_TListView keyDown:];
-[FI_TListView _outlineControlClicked:];
-[FI_TListView expandItem:expandChildren:];
-[FI_TListView collapseItem:collapseChildren:];
-[FI_TListView selectAll:];
-[FI_TListView selectRowIndexes:byExtendingSelection:];
-[FI_TListView frameOfCellAtColumn:row:];
-[FI_TListView frameOfOutlineCellAtRow:];
-[FI_TListView editColumn:row:withEvent:select:];
-[FI_TListView preparedCellAtColumn:row:];
-[FI_TListView renameSelectedItem];
-[FI_TListView startEditingWithNode:renameOp:];
-[FI_TListView stopEditing:];
-[FI_TListView scrollSTFEditorIntoView];
-[FI_TListView adjustForRowChangesDuringEditing];
-[FI_TListView updateSTFEditorLocation];
-[FI_TListView editingSelectionType];
-[FI_TListView shrinkToFitTextViewAboutToOpen];
-[FI_TListView shrinkToFitTextViewEditingComplete:];
-[FI_TListView shrinkToFitTextViewAboutToClose];
-[FI_TListView stfEditorController];
-[FI_TListView _drawDropHighlightOutlineForRow:];
-[FI_TListView setCurrentDropNode:];
-[FI_TListView canDragRowsWithIndexes:atPoint:];
-[FI_TListView shouldCollapseAutoExpandedItemsForDeposited:];
-[FI_TListView updateDraggingItemsForDrag:];
-[FI_TListView draggingEntered:];
-[FI_TListView performDragOperation:];
-[FI_TListView draggingExited:];
-[FI_TListView draggingEnded:];
-[FI_TListView wantsPeriodicDraggingUpdates];
-[FI_TListView _shouldContinueExpandAtLevel:beganAtLevel:];
-[FI_TListView isDroppingOnTagNode];
-[FI_TListView _onlyAcceptRowDropOnContent];
-[FI_TListView addDropFeedbackViews];
-[FI_TListView prepareDraggingDestinationView:forRowIndexes:draggingStyle:];
-[FI_TListView _setUpImmediateActionGestureRecognizers];
-[FI_TListView currentDropNode];

@end

@interface FI_TListViewController : FI_TBrowserViewController <NSOutlineViewDelegate, NSTableViewDelegate, NSOutlineViewDataSource, NSWindowDelegate, NSScrollViewDelegate, TListNameFieldDelegate, TListRowViewDelegate, TListViewDelegate> {
    /* instance variables */
    {shared_ptr<TBestFitFormatterSelector>="__ptr_"^{TBestFitFormatterSelector}"__cntrl_"^{__shared_weak_count}} _dateFormatterSelector;
    B _showDateModified;
    B _showDateCreated;
    B _showDateLastOpened;
    B _showDateAdded;
    B _showSize;
    B _showKind;
    B _showVersion;
    B _showComments;
    B _showLabel;
    B _showICloudStatus;
    B _useRelativeDates;
    B _calculateAllSizes;
    i _sortColumn;
    {TNSRef<NSDictionary, void>="fRef"@"NSDictionary"} _columnSettings;
    {unordered_set<TFENode, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<TFENode> >="__table_"{__hash_table<TFENode, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<TFENode> >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<TFENode, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *>, std::__1::allocator<std::__1::__hash_node<TFENode, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<TFENode, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<TFENode, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::hash<TFENode> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::equal_to<TFENode> >="__value_"f}}} _nodesToRecursivelyExpand;
    B _setupExpandingNodes;
    {unordered_set<TFENode, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<TFENode> >="__table_"{__hash_table<TFENode, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<TFENode> >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<TFENode, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *>, std::__1::allocator<std::__1::__hash_node<TFENode, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<TFENode, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<TFENode, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::hash<TFENode> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::equal_to<TFENode> >="__value_"f}}} _nodesToExpand;
    B _isRecursivelyCollapsing;
    B _ignoreIncomingCollapses;
    B _updatingColumns;
    B _nodesBeingDraggedAreAllAtTheRootLevel;
    B _editing;
    {TNSRef<FI_TListNameCellView, void>="fRef"@"FI_TListNameCellView"} _originalEditedNameCellView;
    {vector<std::__1::pair<TFENode, TFENode>, std::__1::allocator<std::__1::pair<TFENode, TFENode> > >="__begin_"^{pair<TFENode, TFENode>}"__end_"^{pair<TFENode, TFENode>}"__end_cap_"{__compressed_pair<std::__1::pair<TFENode, TFENode> *, std::__1::allocator<std::__1::pair<TFENode, TFENode> > >="__value_"^{pair<TFENode, TFENode>}}} _disclosedAliasNodes;
    {TNSRef<FI_TListHeaderRowView, void>="fRef"@"FI_TListHeaderRowView"} _headerRowView;
    {TNSRef<NSFont, void>="fRef"@"NSFont"} _monospacedDigitsCellViewFont;
    {TNSRef<NSFont, void>="fRef"@"NSFont"} _cellViewFont;
    q _cachedMaximumDepth;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _fakeHeaderRowNode;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _nodeBeingReloaded;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _dateTimeFormattersChangedObserver;
    @"NSLayoutGuide" _nameCellViewMasterLayoutGuide;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _nameCellViewMasterLayoutGuideFrameDidChangeObserver;
}

@property (TB,N,V_showDateModified) showDateModified;
@property (TB,N,V_showDateCreated) showDateCreated;
@property (TB,N,V_showDateLastOpened) showDateLastOpened;
@property (TB,N,V_showDateAdded) showDateAdded;
@property (TB,N,V_showSize) showSize;
@property (TB,N,V_showKind) showKind;
@property (TB,N,V_showVersion) showVersion;
@property (TB,N,V_showComments) showComments;
@property (TB,N,V_showLabel) showLabel;
@property (TB,N,V_showICloudStatus) showICloudStatus;
@property (TB,N,V_useRelativeDates) useRelativeDates;
@property (TB,N,V_calculateAllSizes) calculateAllSizes;
@property (Ti,D,N) sortColumn;
@property (T@"NSDictionary",&,D,N) columnSettings;
@property (TB,N,V_updatingColumns) updatingColumns;
@property (TB,N,V_nodesBeingDraggedAreAllAtTheRootLevel) nodesBeingDraggedAreAllAtTheRootLevel;
@property (TB,N,GisEditing,V_editing) editing;
@property (T@"FI_TListNameCellView",&,D,N) originalEditedNameCellView;
@property (T@"FI_TListHeaderRowView",&,D,N) headerRowView;
@property (T{TFENode=^{OpaqueNodeRef}},N,V_nodeBeingReloaded) nodeBeingReloaded;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;
@property (Tc,S_setWantsPageAlignedHorizontalAxis:) _wantsPageAlignedHorizontalAxis;
@property (Tc,S_setWantsPageAlignedVerticalAxis:) _wantsPageAlignedVerticalAxis;
@property (T{TFENode=^{OpaqueNodeRef}}) nodeToDoubleClick;
@property (TB,GisTornDown) tornDown;
@property (TB,N,GisGrouping) grouping;
@property (T@"FI_TBrowserViewDataSource",&,N) dataSource;
@property (T@"NSEvent",&,N) mouseDownEventForDrag;

/* class methods */
+[FI_TListViewController updateMasterLayoutGuide:containerView:];
+[FI_TListViewController firstAuthorOfNode:];
+[FI_TListViewController updateTitleForNameCellView:node:font:isInICloud:showSize:];
+[FI_TListViewController updateEjectButtonForNameCellView:node:];
+[FI_TListViewController updateSyncBadgeForNameCellView:node:isVisible:];
+[FI_TListViewController updateSyncBadgeForICloudStatusCellView:node:font:];
+[FI_TListViewController updateScreenTimeBadgeForNameCellView:node:];
+[FI_TListViewController updateVendorBadgeForNameCellView:node:scaleFactor:cloudMode:darkBackground:];
+[FI_TListViewController updateProgressForNameCellView:progressStatus:isVisible:];
+[FI_TListViewController updateProgressForICloudStatusCellView:progressStatus:isVisible:];
+[FI_TListViewController updateProgressForSizeCellView:progressStatus:isVisible:];
+[FI_TListViewController updateKindForCellView:node:];
+[FI_TListViewController updateProperty:cellView:node:];
+[FI_TListViewController updateTagsForNameCellView:node:];
+[FI_TListViewController updateTagsForCellView:node:];

/* instance methods */
-[FI_TListViewController initCommon];
-[FI_TListViewController viewLoaded];
-[FI_TListViewController updateWidthForColumn:];
-[FI_TListViewController aboutToTearDown];
-[FI_TListViewController containsNode:];
-[FI_TListViewController setColumnAutoResizing:];
-[FI_TListViewController splitNodeGetBrowserIdentity:];
-[FI_TListViewController splitNodeGetDatasourceIdentity:];
-[FI_TListViewController indexForNode:];
-[FI_TListViewController nodeAtIndex:];
-[FI_TListViewController nodeAtPoint:includeTarget:];
-[FI_TListViewController buildBrowserParentToChildrenMap:forContainerNode:];
-[FI_TListViewController nibName];
-[FI_TListViewController includeBadgeInIconImage];
-[FI_TListViewController reloadIconsInView];
-[FI_TListViewController viewStyle];
-[FI_TListViewController setDataSource:];
-[FI_TListViewController getSelectedNodesFromView:upTo:];
-[FI_TListViewController setSelectedNodeIfAllowed:];
-[FI_TListViewController itemCount];
-[FI_TListViewController selectedNodesCount];
-[FI_TListViewController shouldCloseContainer:];
-[FI_TListViewController frameForNode:];
-[FI_TListViewController iconFrameForNode:];
-[FI_TListViewController invalidateThumbnailForKeyNodes:];
-[FI_TListViewController idealContentSize];
-[FI_TListViewController makeCellViewForDragImage:];
-[FI_TListViewController makeDragImageForNode:includeIcon:includeText:outTextFrame:];
-[FI_TListViewController newRestoreImageForNode:outRect:];
-[FI_TListViewController dragFlockLabelImageForNode:outFrame:inView:];
-[FI_TListViewController dragFlockIconImageForNode:atIconSize:inView:];
-[FI_TListViewController deselectAllNodes];
-[FI_TListViewController handleDoubleClick:];
-[FI_TListViewController shouldDelayNextPreviewPaneRetargetForCurrentKey:];
-[FI_TListViewController handleKeyDown:currentKey:];
-[FI_TListViewController revealNodes:select:];
-[FI_TListViewController indexSetForNodes:];
-[FI_TListViewController setSelectedNodes:byExtendingSelection:];
-[FI_TListViewController selectAllNodes];
-[FI_TListViewController getVisibleNodes:];
-[FI_TListViewController nodeIsSelected:];
-[FI_TListViewController scrollToLeftMargin];
-[FI_TListViewController newImageForRow:outRect:];
-[FI_TListViewController node:isAChildInViewOfNodes:];
-[FI_TListViewController startEditingSelectedRow];
-[FI_TListViewController startEditingWithNode:renameOp:];
-[FI_TListViewController stopEditing:];
-[FI_TListViewController editingSelectionType];
-[FI_TListViewController updateSTFEditorLocation];
-[FI_TListViewController outlineView:shouldEditTableColumn:item:];
-[FI_TListViewController originalEditedNameCellView];
-[FI_TListViewController setOriginalEditedNameCellView:];
-[FI_TListViewController isDateSortBy:];
-[FI_TListViewController rowHeightForIconAndText];
-[FI_TListViewController configureRowHeight];
-[FI_TListViewController shouldDiscloseSubFolderContents];
-[FI_TListViewController configureIndentation];
-[FI_TListViewController dataSourceChanged:];
-[FI_TListViewController dataSourceItemsDidChange:];
-[FI_TListViewController updateCellViewsDisabledStateAtRow:node:];
-[FI_TListViewController openContainers:];
-[FI_TListViewController closeContainers:];
-[FI_TListViewController invertSortOrder:];
-[FI_TListViewController sortColumn];
-[FI_TListViewController setSortColumn:];
-[FI_TListViewController thumbnailTargetNodeForNode:];
-[FI_TListViewController thumbnailTargetNodeFromContainerNode:];
-[FI_TListViewController listView];
-[FI_TListViewController headerRowView];
-[FI_TListViewController setHeaderRowView:];
-[FI_TListViewController nodesWithViews];
-[FI_TListViewController popoverAnchorViewForNode:];
-[FI_TListViewController selectAll:];
-[FI_TListViewController setInitialConfigInProgress:];
-[FI_TListViewController setIconSize:];
-[FI_TListViewController setTextSize:];
-[FI_TListViewController setColumnVisibility:visible:];
-[FI_TListViewController isColumnVisible:];
-[FI_TListViewController setShowDateModified:];
-[FI_TListViewController setShowDateCreated:];
-[FI_TListViewController setShowDateLastOpened:];
-[FI_TListViewController setShowDateAdded:];
-[FI_TListViewController setShowICloudStatus:];
-[FI_TListViewController setShowSize:];
-[FI_TListViewController setShowKind:];
-[FI_TListViewController setShowVersion:];
-[FI_TListViewController setShowComments:];
-[FI_TListViewController setShowLabel:];
-[FI_TListViewController updateDateFormattersAndAttributes];
-[FI_TListViewController setUseRelativeDates:];
-[FI_TListViewController handleDateFormatterChange];
-[FI_TListViewController shouldCalculateFolderSizes:];
-[FI_TListViewController reloadColumnWithColumnProperty:];
-[FI_TListViewController setCalculateAllSizes:];
-[FI_TListViewController setShowIconPreview:];
-[FI_TListViewController columnSettings];
-[FI_TListViewController setColumnSettings:];
-[FI_TListViewController columnSettingsDidChange];
-[FI_TListViewController cmdToggleDateModified:];
-[FI_TListViewController cmdToggleSize:];
-[FI_TListViewController cmdToggleDateLastOpened:];
-[FI_TListViewController cmdToggleDateAdded:];
-[FI_TListViewController validateToggleBladeRunnerStatus:];
-[FI_TListViewController cmdToggleBladeRunnerStatus:];
-[FI_TListViewController cmdToggleDateCreated:];
-[FI_TListViewController cmdToggleLabels:];
-[FI_TListViewController cmdToggleComments:];
-[FI_TListViewController cmdToggleKind:];
-[FI_TListViewController cmdToggleVersion:];
-[FI_TListViewController validateIncreaseIconSize:];
-[FI_TListViewController validateDecreaseIconSize:];
-[FI_TListViewController cmdIncreaseIconSize:];
-[FI_TListViewController cmdDecreaseIconSize:];
-[FI_TListViewController privateBindSettings];
-[FI_TListViewController addSpotlightColumnWithColumnPropertyIfNeeded:withSettings:];
-[FI_TListViewController setResizeCursorForColumn:];
-[FI_TListViewController resizeColumnFromRight:withEvent:];
-[FI_TListViewController resetICloudMode:];
-[FI_TListViewController updateIconForNameCellView:node:];
-[FI_TListViewController updateSyncBadgeForRowView:node:];
-[FI_TListViewController updateProgressForRowView:node:];
-[FI_TListViewController updateSizeForSizeCellView:node:];
-[FI_TListViewController refreshNodeSettings:];
-[FI_TListViewController isGroupNode:];
-[FI_TListViewController menuNeedsUpdate:];
-[FI_TListViewController outlineView:shouldSelectItem:];
-[FI_TListViewController outlineView:shouldShowOutlineCellForItem:];
-[FI_TListViewController makeCellViewWithColumn:node:];
-[FI_TListViewController outlineView:viewForTableColumn:item:];
-[FI_TListViewController updateCellView:node:];
-[FI_TListViewController outlineView:heightOfRowByItem:];
-[FI_TListViewController outlineView:rowViewForItem:];
-[FI_TListViewController outlineView:didRemoveRowView:forRow:];
-[FI_TListViewController outlineView:isGroupItem:];
-[FI_TListViewController outlineViewSelectionDidChange:];
-[FI_TListViewController isNodeBeingReloaded:];
-[FI_TListViewController parentForNotificationHelper:];
-[FI_TListViewController outlineViewItemWillExpand:];
-[FI_TListViewController outlineViewItemDidExpand:];
-[FI_TListViewController outlineViewItemWillCollapse:];
-[FI_TListViewController outlineViewItemDidCollapse:];
-[FI_TListViewController outlineView:didClickTableColumn:];
-[FI_TListViewController updateHeaderRowView];
-[FI_TListViewController maximumDisclosedDepth];
-[FI_TListViewController isRecursivelyExpanding];
-[FI_TListViewController willExpandNode:recursively:];
-[FI_TListViewController willCollapseNode:recursively:];
-[FI_TListViewController minNameColumnWidth];
-[FI_TListViewController adjustNameColumnWidth];
-[FI_TListViewController didChangeColumnWidthForColumn:];
-[FI_TListViewController outlineViewColumnDidResize:];
-[FI_TListViewController outlineViewColumnDidMove:];
-[FI_TListViewController outlineView:didDragTableColumn:];
-[FI_TListViewController outlineView:shouldReorderColumn:toColumn:];
-[FI_TListViewController outlineView:writeItems:toPasteboard:];
-[FI_TListViewController outlineView:shouldAutoExpandItem:];
-[FI_TListViewController outlineView:selectionIndexesForProposedSelection:];
-[FI_TListViewController outlineView:sizeToFitWidthOfColumn:];
-[FI_TListViewController headerRowView:viewForTableColumn:];
-[FI_TListViewController headerRowView:updateCellView:forTableColumn:];
-[FI_TListViewController headerRowViewColumns];
-[FI_TListViewController nodeIsSpringable:];
-[FI_TListViewController typeSelectCandidateNodes];
-[FI_TListViewController nextNodeInViewAfter:];
-[FI_TListViewController outlineView:typeSelectStringForTableColumn:item:];
-[FI_TListViewController outlineView:shouldTypeSelectForEvent:withCurrentSearchString:];
-[FI_TListViewController selectionShouldChangeInOutlineView:];
-[FI_TListViewController browserViewState];
-[FI_TListViewController restoreBrowserViewState:];
-[FI_TListViewController saveScrollPosition];
-[FI_TListViewController suggestedAttributes];
-[FI_TListViewController cmdSpotlightAttribute:];
-[FI_TListViewController menuForColumnHeaders];
-[FI_TListViewController outlineNodeFromFINode:];
-[FI_TListViewController nodeCanBeDisclosed:];
-[FI_TListViewController outlineView:isItemExpandable:];
-[FI_TListViewController outlineView:numberOfChildrenOfItem:];
-[FI_TListViewController outlineView:child:ofItem:];
-[FI_TListViewController outlineView:objectValueForTableColumn:byItem:];
-[FI_TListViewController outlineView:validateDrop:proposedItem:proposedChildIndex:];
-[FI_TListViewController outlineView:acceptDrop:item:childIndex:];
-[FI_TListViewController showDateModified];
-[FI_TListViewController showDateCreated];
-[FI_TListViewController showDateLastOpened];
-[FI_TListViewController showDateAdded];
-[FI_TListViewController showSize];
-[FI_TListViewController showKind];
-[FI_TListViewController showVersion];
-[FI_TListViewController showComments];
-[FI_TListViewController showLabel];
-[FI_TListViewController showICloudStatus];
-[FI_TListViewController useRelativeDates];
-[FI_TListViewController calculateAllSizes];
-[FI_TListViewController updatingColumns];
-[FI_TListViewController setUpdatingColumns:];
-[FI_TListViewController nodesBeingDraggedAreAllAtTheRootLevel];
-[FI_TListViewController setNodesBeingDraggedAreAllAtTheRootLevel:];
-[FI_TListViewController isEditing];
-[FI_TListViewController setEditing:];
-[FI_TListViewController nodeBeingReloaded];
-[FI_TListViewController setNodeBeingReloaded:];

@end

@interface FI_TListViewSettings : NSObject {
    /* instance variables */
    @"NSMutableDictionary" _settings;
    @"NSMutableDictionary" _columnSettings;
}

@property (T@"NSMutableDictionary",&,N,V_settings) settings;
@property (Td,N) iconSize;
@property (Td,N) textSize;
@property (TB,N) useRelativeDates;
@property (TB,N) calculateAllSizes;
@property (TB,N) showIconPreview;
@property (Ti,N) sortColumn;
@property (TB,N) userDidChangeSort;
@property (T@"NSMutableDictionary",&,N,V_columnSettings) columnSettings;
@property (T{CGPoint=dd},N) scrollPosition;

/* class methods */
+[FI_TListViewSettings columnDictionaryForWidth:index:sortOrder:visibility:];
+[FI_TListViewSettings columnDictionaryFromColumnArray:];
+[FI_TListViewSettings columnIsSpotlightAttribute:];
+[FI_TListViewSettings columnIsBuiltInColumn:];
+[FI_TListViewSettings isSnowLeopardColumn:];
+[FI_TListViewSettings defaultSettingsForNewUser];
+[FI_TListViewSettings settingsFromBrowserSettings:];
+[FI_TListViewSettings settingsFromPList:];
+[FI_TListViewSettings settingsFromViewOptions:];
+[FI_TListViewSettings settingsForNode:];
+[FI_TListViewSettings backwardCompatibleSettings:];
+[FI_TListViewSettings extendedSettings:];
+[FI_TListViewSettings useExtendedSettings:];
+[FI_TListViewSettings settingsFromExtendedSettings:];

/* instance methods */
-[FI_TListViewSettings initWithListBrowserSettings:];
-[FI_TListViewSettings initWithPList:];
-[FI_TListViewSettings dealloc];
-[FI_TListViewSettings addDateAddedSettingsIfNeeded];
-[FI_TListViewSettings addBladeRunnerStatusSettingsIfNeeded:];
-[FI_TListViewSettings checkNumberSettingForKey:lowValue:highValue:];
-[FI_TListViewSettings checkIntegrity];
-[FI_TListViewSettings setIconSize:];
-[FI_TListViewSettings iconSize];
-[FI_TListViewSettings setTextSize:];
-[FI_TListViewSettings textSize];
-[FI_TListViewSettings setUseRelativeDates:];
-[FI_TListViewSettings useRelativeDates];
-[FI_TListViewSettings setCalculateAllSizes:];
-[FI_TListViewSettings calculateAllSizes];
-[FI_TListViewSettings setShowIconPreview:];
-[FI_TListViewSettings showIconPreview];
-[FI_TListViewSettings setSortColumn:];
-[FI_TListViewSettings sortColumn];
-[FI_TListViewSettings setWidthForColumn:width:];
-[FI_TListViewSettings widthForColumn:];
-[FI_TListViewSettings addSpotlightListViewColumn:];
-[FI_TListViewSettings setColumnsOrder:];
-[FI_TListViewSettings columnPropertiesInOrder];
-[FI_TListViewSettings indexForColumn:];
-[FI_TListViewSettings setSortOrderAscendingForColumn:ascending:];
-[FI_TListViewSettings sortOrderAscendingForColumn:];
-[FI_TListViewSettings setVisibleForColumn:visible:];
-[FI_TListViewSettings visibleForColumn:];
-[FI_TListViewSettings columnPropertyAtIndex:];
-[FI_TListViewSettings columnCount];
-[FI_TListViewSettings setScrollPosition:];
-[FI_TListViewSettings scrollPosition];
-[FI_TListViewSettings userDidChangeSort];
-[FI_TListViewSettings setUserDidChangeSort:];
-[FI_TListViewSettings isEquivalentTo:];
-[FI_TListViewSettings settings];
-[FI_TListViewSettings setSettings:];
-[FI_TListViewSettings columnSettings];
-[FI_TListViewSettings setColumnSettings:];

@end

@interface FI_TLoadingView : FI_TUpdateLayerView

/* instance methods */
-[FI_TLoadingView initCommon];
-[FI_TLoadingView updateLayer];

@end

@interface FI_TLoadingViewController : FI_TViewController {
    /* instance variables */
    B _hasVerticalScroller;
    q _verticalScrollElasticity;
    B _hasHorizontalScroller;
    q _horizontalScrollElasticity;
}

/* instance methods */
-[FI_TLoadingViewController nibName];
-[FI_TLoadingViewController configForOverlay:];
-[FI_TLoadingViewController undoConfigForOverlay:];

@end

@interface FI_TLocAwareTableView : FI_TTableView

/* instance methods */
-[FI_TLocAwareTableView awakeCommon];
-[FI_TLocAwareTableView sizeTableHeaderCellsToFit];

@end

@interface FI_TMDUserSearch : NSObject {
    /* instance variables */
    @"NSString" _filter;
    @"NSArray" _scope;
    @"NSArray" _slices;
    @"NSNumber" _searchSystemFiles;
    @"NSNumber" _fileNameOnly;
    @"NSNumber" _searchNonFinderFiles;
}

@property (T@"NSString",&,V_filter) filter;
@property (T@"NSArray",&,V_scope) scope;
@property (T@"NSArray",&,V_slices) slices;
@property (T@"NSNumber",&,V_searchSystemFiles) searchSystemFiles;
@property (T@"NSNumber",&,V_fileNameOnly) fileNameOnly;
@property (T@"NSNumber",&,V_searchNonFinderFiles) searchNonFinderFiles;

/* instance methods */
-[FI_TMDUserSearch encodeWithCoder:];
-[FI_TMDUserSearch initWithCoder:];
-[FI_TMDUserSearch copyWithZone:];
-[FI_TMDUserSearch dealloc];
-[FI_TMDUserSearch filter];
-[FI_TMDUserSearch setFilter:];
-[FI_TMDUserSearch scope];
-[FI_TMDUserSearch setScope:];
-[FI_TMDUserSearch searchSystemFiles];
-[FI_TMDUserSearch setSearchSystemFiles:];
-[FI_TMDUserSearch fileNameOnly];
-[FI_TMDUserSearch setFileNameOnly:];
-[FI_TMDUserSearch searchNonFinderFiles];
-[FI_TMDUserSearch setSearchNonFinderFiles:];
-[FI_TMDUserSearch slices];
-[FI_TMDUserSearch setSlices:];

@end

@interface FI_TMarginedTextCell : FI_TTextCell {
    /* instance variables */
    d _leftMargin;
    d _rightMargin;
    B _subpixelAntialiasing;
}

@property (Td,N,V_leftMargin) leftMargin;
@property (Td,N,V_rightMargin) rightMargin;
@property (TB,N,V_subpixelAntialiasing) subpixelAntialiasing;

/* instance methods */
-[FI_TMarginedTextCell initCommon];
-[FI_TMarginedTextCell cellSizeForBounds:];
-[FI_TMarginedTextCell titleRectForBounds:];
-[FI_TMarginedTextCell drawInteriorWithFrame:inView:];
-[FI_TMarginedTextCell leftMargin];
-[FI_TMarginedTextCell setLeftMargin:];
-[FI_TMarginedTextCell rightMargin];
-[FI_TMarginedTextCell setRightMargin:];
-[FI_TMarginedTextCell subpixelAntialiasing];
-[FI_TMarginedTextCell setSubpixelAntialiasing:];

@end

@interface FI_TMediaBrowserViewController : FI_TBrowserViewController {
    /* instance variables */
    Q _browserType;
    {NSEdgeInsets="top"d"left"d"bottom"d"right"d} _contentInsets;
}

@property (T@"NSString",C,D,N) searchNSString;

/* instance methods */
-[FI_TMediaBrowserViewController loadView];
-[FI_TMediaBrowserViewController viewLoaded];
-[FI_TMediaBrowserViewController mediaBrowserView];
-[FI_TMediaBrowserViewController aboutToTearDown];
-[FI_TMediaBrowserViewController dataSourceChanged:];
-[FI_TMediaBrowserViewController updateSubviewContentInsets:];
-[FI_TMediaBrowserViewController containsNode:];
-[FI_TMediaBrowserViewController indexForNode:];
-[FI_TMediaBrowserViewController typeSelectCandidateNodes];
-[FI_TMediaBrowserViewController viewStyle];
-[FI_TMediaBrowserViewController reloadIconsInView];
-[FI_TMediaBrowserViewController getSelectedNodesFromView:upTo:];
-[FI_TMediaBrowserViewController selectedURLs];
-[FI_TMediaBrowserViewController itemCount];
-[FI_TMediaBrowserViewController selectedNodesCount];
-[FI_TMediaBrowserViewController frameForNode:];
-[FI_TMediaBrowserViewController deselectAllNodes];
-[FI_TMediaBrowserViewController revealNodes:select:];
-[FI_TMediaBrowserViewController indexSetForNodes:];
-[FI_TMediaBrowserViewController setSelectedNodes:byExtendingSelection:];
-[FI_TMediaBrowserViewController selectAllNodes];
-[FI_TMediaBrowserViewController getVisibleNodes:];
-[FI_TMediaBrowserViewController nodeIsSelected:];
-[FI_TMediaBrowserViewController urlIsDimmed:];
-[FI_TMediaBrowserViewController mediaBrowserView:shouldSelectMediaObject:];
-[FI_TMediaBrowserViewController mediaBrowserView:attributedDisplayNameForMediaObject:];
-[FI_TMediaBrowserViewController mediaBrowserView:shouldPreviewDoubleClickedItem:];
-[FI_TMediaBrowserViewController mediaBrowserViewSelectionDidChange:];
-[FI_TMediaBrowserViewController privateBindSettings];
-[FI_TMediaBrowserViewController startEditingWithNode:renameOp:];
-[FI_TMediaBrowserViewController stopEditing:];
-[FI_TMediaBrowserViewController updateSTFEditorLocation];
-[FI_TMediaBrowserViewController searchString];
-[FI_TMediaBrowserViewController searchNSString];
-[FI_TMediaBrowserViewController setSearchNSString:];

@end

@interface FI_TMenuItem : NSMenuItem {
    /* instance variables */
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _actionToInvoke;
    {function<bool (FI_TMenuItem *)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<bool (FI_TMenuItem *)>}} _validator;
}

@property (T{function<void ()>={type=[32C]}^{__base<void ()>}},N,V_actionToInvoke) actionToInvoke;
@property (T{function<bool (FI_TMenuItem *)>={type=[32C]}^{__base<bool (FI_TMenuItem *)>}},N,V_validator) validator;

/* instance methods */
-[FI_TMenuItem initWithTitle:keyEquivalent:actionToInvoke:];
-[FI_TMenuItem initWithTitle:keyEquivalent:actionToInvoke:validator:];
-[FI_TMenuItem validateUserInterfaceItem:];
-[FI_TMenuItem invokeGlue:];
-[FI_TMenuItem setActionToInvoke:];
-[FI_TMenuItem actionToInvoke];
-[FI_TMenuItem validator];
-[FI_TMenuItem setValidator:];

@end

@interface FI_TMidnightTimer : NSObject {
    /* instance variables */
    {TNSRef<NSTimer, void>="fRef"@"NSTimer"} _midnightTimer;
    {TNSRef<NSDate, void>="fRef"@"NSDate"} _midnightFireDate;
    {TNSRef<NSDateComponents, void>="fRef"@"NSDateComponents"} _dateComponents;
    {vector<TNotificationCenterObserver, std::__1::allocator<TNotificationCenterObserver> >="__begin_"^{TNotificationCenterObserver}"__end_"^{TNotificationCenterObserver}"__end_cap_"{__compressed_pair<TNotificationCenterObserver *, std::__1::allocator<TNotificationCenterObserver> >="__value_"^{TNotificationCenterObserver}}} _observers;
    {TNSWeakPtr<FI_TRunAfterHelper, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _checkTimerAndFireDateToken;
}

/* instance methods */
-[FI_TMidnightTimer init];
-[FI_TMidnightTimer aboutToTearDown];
-[FI_TMidnightTimer postNotificationIfDayChanged];
-[FI_TMidnightTimer _systemTimeChanged];
-[FI_TMidnightTimer _midnightPassed];
-[FI_TMidnightTimer _setUpMidnightTimer];
-[FI_TMidnightTimer _checkTimerAndFireDate];
-[FI_TMidnightTimer checkTimersAfterSleeping:];

@end

@interface FI_TMiniFileSizeFormatter : FI_TFileSizeFormatter

/* class methods */
+[FI_TMiniFileSizeFormatter sharedFormatter];

/* instance methods */
-[FI_TMiniFileSizeFormatter initCommon];

@end

@interface FI_TMouseOverButton : FI_TButton {
    /* instance variables */
    i _mouseState;
    {function<NSImage *(NSView *, MouseState)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<NSImage *(NSView *, MouseState)>}} _imageForStateGetter;
    {TNSRef<NSTrackingArea, void>="fRef"@"NSTrackingArea"} _trackingArea;
    {vector<TNotificationCenterObserver, std::__1::allocator<TNotificationCenterObserver> >="__begin_"^{TNotificationCenterObserver}"__end_"^{TNotificationCenterObserver}"__end_cap_"{__compressed_pair<TNotificationCenterObserver *, std::__1::allocator<TNotificationCenterObserver> >="__value_"^{TNotificationCenterObserver}}} _observers;
    {TNSRef<FI_TInlineProgressView, void>="fRef"@"FI_TInlineProgressView"} _progressView;
}

@property (Ti,N,V_mouseState) mouseState;
@property (T@"FI_TInlineProgressView",R,D) progressView;

/* instance methods */
-[FI_TMouseOverButton initCommon];
-[FI_TMouseOverButton addProgressViewIfNeeded];
-[FI_TMouseOverButton removeProgressViewIfNeeded];
-[FI_TMouseOverButton progressView];
-[FI_TMouseOverButton viewWillMoveToWindow:];
-[FI_TMouseOverButton layout];
-[FI_TMouseOverButton aboutToTearDown];
-[FI_TMouseOverButton initTracking];
-[FI_TMouseOverButton updateTrackingAreas];
-[FI_TMouseOverButton updateImage];
-[FI_TMouseOverButton setImageForStateGetter:];
-[FI_TMouseOverButton mouseDown:];
-[FI_TMouseOverButton mouseUp:];
-[FI_TMouseOverButton updateForMouseOver];
-[FI_TMouseOverButton updateForMouseOut];
-[FI_TMouseOverButton mouseEntered:];
-[FI_TMouseOverButton mouseExited:];
-[FI_TMouseOverButton windowDidBecomeKey];
-[FI_TMouseOverButton windowDidResignKey];
-[FI_TMouseOverButton setHidden:];
-[FI_TMouseOverButton accessibilityAttributeNames];
-[FI_TMouseOverButton accessibilityAttributeValue:];
-[FI_TMouseOverButton mouseState];
-[FI_TMouseOverButton setMouseState:];

@end

@interface FI_TNSSharedFileListItem : NSObject {
    /* instance variables */
    {unique_ptr<TSharedFileListItem, std::__1::default_delete<TSharedFileListItem> >="__ptr_"{__compressed_pair<TSharedFileListItem *, std::__1::default_delete<TSharedFileListItem> >="__value_"^{TSharedFileListItem}}} _item;
}

/* instance methods */
-[FI_TNSSharedFileListItem initWithSFLItem:];
-[FI_TNSSharedFileListItem item];
-[FI_TNSSharedFileListItem displayName];
-[FI_TNSSharedFileListItem url];
-[FI_TNSSharedFileListItem icon];
-[FI_TNSSharedFileListItem iconAsImage];

@end

@interface FI_TNewAliasOperation : FI_TRenameOperation {
    /* instance variables */
    {unordered_map<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > >, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > > > >="__table_"{__hash_table<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, std::__1::hash<TFENode>, true>, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, std::__1::equal_to<TFENode>, true>, std::__1::allocator<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > > > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, std::__1::hash<TFENode>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, std::__1::equal_to<TFENode>, true> >="__value_"f}}} _recordsTable;
    {__hash_map_const_iterator<std::__1::__hash_const_iterator<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, void *> *> >="__i_"{__hash_const_iterator<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, void *> *>="__node_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, std::__1::vector<std::__1::pair<TFENode, TFENodePropertyList>, std::__1::allocator<std::__1::pair<TFENode, TFENodePropertyList> > > >, void *> *>}}} _recordsTableIter;
    {__wrap_iter<const std::__1::pair<TFENode, TFENodePropertyList> *>="__i"^{pair<TFENode, TFENodePropertyList>}} _recordIter;
    B _addAliasSuffix;
    B _creatingAliasInPBF;
    B _isRenaming;
    B _redirectedToDesktop;
}

@property (TB,R,N,GisRedirectedToDesktop,V_redirectedToDesktop) redirectedToDesktop;

/* class methods */
+[FI_TNewAliasOperation operationWithNodes:properties:destinationNode:allowInteraction:addAliasSuffix:allowRedirection:delegate:];

/* instance methods */
-[FI_TNewAliasOperation authorizationPrompt];
-[FI_TNewAliasOperation makeDelegate];
-[FI_TNewAliasOperation configureOperationRecord:forNode:];
-[FI_TNewAliasOperation reconfigureToRenameNodes:];
-[FI_TNewAliasOperation createNewAliases];
-[FI_TNewAliasOperation isDoneCreatingAliases];
-[FI_TNewAliasOperation createNewAlias:properties:addAliasSuffix:];
-[FI_TNewAliasOperation handleSuboperationCompleted:targetNode:];
-[FI_TNewAliasOperation isRedirectedToDesktop];

@end

@interface FI_TNewAliasOperationDelegate : FI_TFileSystemOperationDelegate {
    /* instance variables */
    B _allowInteraction;
}

@property (TB,V_allowInteraction) allowInteraction;

/* class methods */
+[FI_TNewAliasOperationDelegate makeDelegate];

/* instance methods */
-[FI_TNewAliasOperationDelegate asyncNodeOperation:errorNotification:error:reply:];
-[FI_TNewAliasOperationDelegate asyncNodeOperation:uniqueNameProc:seedFileSuffix:reservedName:];
-[FI_TNewAliasOperationDelegate allowInteraction];
-[FI_TNewAliasOperationDelegate setAllowInteraction:];

@end

@interface FI_TNewFolderOperation : FI_TRenameOperation {
    /* instance variables */
    B _isRenaming;
}

/* instance methods */
-[FI_TNewFolderOperation makeDelegate];
-[FI_TNewFolderOperation configureOperationRecord:forNode:];
-[FI_TNewFolderOperation reconfigureToRenameNodes:];
-[FI_TNewFolderOperation authorizationPrompt];
-[FI_TNewFolderOperation createNewFolder:properties:];

@end

@interface FI_TNewFolderOperationDelegate : FI_TFileSystemOperationDelegate

/* instance methods */
-[FI_TNewFolderOperationDelegate asyncNodeOperation:uniqueNameProc:seedFileSuffix:reservedName:];

@end

@interface FI_TNodeViewSettings : NSObject {
    /* instance variables */
    d _iconViewIconSize;
    d _iconViewGridSpacing;
    {CGPoint="x"d"y"d} _iconViewGridOffset;
    d _iconViewTextSize;
    B _iconViewLabelOnBottom;
    B _iconViewShowItemInfo;
    B _iconViewShowIconPreview;
    i _iconViewArrangeBy;
    i _iconViewBackgroundType;
    B _iconViewHideColorWell;
    B _iconViewHideImageWell;
    {TNSRef<NSColor, void>="fRef"@"NSColor"} _iconViewBackgroundColor;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _iconViewBackgroundImage;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _iconViewBackgroundImageNode;
    {CGPoint="x"d"y"d} _iconViewScrollPosition;
    d _listViewIconSize;
    d _listViewTextSize;
    B _listViewShowDateModified;
    B _listViewShowDateCreated;
    B _listViewShowDateAdded;
    B _listViewShowDateLastOpened;
    B _listViewShowSize;
    B _listViewShowKind;
    B _listViewShowVersion;
    B _listViewShowComments;
    B _listViewShowLabel;
    B _listViewShowICloudStatus;
    B _listViewUseRelativeDates;
    B _listViewCalculateAllSizes;
    B _listViewShowIconPreview;
    i _listViewSortColumn;
    B _listViewSortOrderAscending;
    {TNSRef<NSMutableDictionary, void>="fRef"@"NSMutableDictionary"} _listViewColumnSettings;
    {CGPoint="x"d"y"d} _listViewScrollPosition;
    B _userHasChangedListViewSort;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _node;
    B _browseWithCustomViewStyle;
    i _customViewStyle;
    i _viewStyle;
    B _isLinen;
    B _isAppCentric;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _arrangeBy;
    i _sortBy;
    i _groupBy;
    {unique_ptr<Browser::TIconBrowserSettings, std::__1::default_delete<Browser::TIconBrowserSettings> >="__ptr_"{__compressed_pair<Browser::TIconBrowserSettings *, std::__1::default_delete<Browser::TIconBrowserSettings> >="__value_"^{TIconBrowserSettings}}} _iconBrowserSettings;
    {unique_ptr<Browser::TListBrowserSettings, std::__1::default_delete<Browser::TListBrowserSettings> >="__ptr_"{__compressed_pair<Browser::TListBrowserSettings *, std::__1::default_delete<Browser::TListBrowserSettings> >="__value_"^{TListBrowserSettings}}} _listBrowserSettings;
    B _refreshing;
    B _settingsChanged;
    {TNSRef<FI_TListViewSettings, void>="fRef"@"FI_TListViewSettings"} _listViewSettings;
    {TNSRef<FI_TIconViewSettings, void>="fRef"@"FI_TIconViewSettings"} _iconViewSettings;
}

@property (T{TFENode=^{OpaqueNodeRef}},R,N,V_node) node;
@property (Ti,N) viewStyleForViewOptions;
@property (Ti,D,N) viewStyle;
@property (TB,N,V_isLinen) isLinen;
@property (TB,N,V_isAppCentric) isAppCentric;
@property (Ti,N,V_customViewStyle) customViewStyle;
@property (TB,N,V_browseWithCustomViewStyle) browseWithCustomViewStyle;
@property (TB,R,N) isGrouping;
@property (Ti,N) groupBy;
@property (Ti,D,N) sortBy;
@property (T@"NSString",&,D,N) arrangeBy;
@property (Ti,N) nodeCustomViewStyleIndex;
@property (TB,N) nodeHasCustomViewStyle;
@property (TB,N) nodeCanHaveCustomViewStyle;
@property (TB,R,N) showGroupByPopup;
@property (TB,N,V_refreshing) refreshing;
@property (T@"NSString",N) windowName;
@property (TB,R,D,N) isSearch;
@property (TB,R,D,N) disabledViewOptionsForTarget;
@property (TB,R,D,N) isDesktop;
@property (TB,R,N) showDefaultsButton;
@property (TB,N,V_settingsChanged) settingsChanged;
@property (TB,R,N) nodeCanArrangeByName;
@property (TB,R,N) nodeCanArrangeByKind;
@property (TB,R,N) nodeCanArrangeByTags;
@property (TB,R,N) nodeCanArrangeByApplication;
@property (TB,R,N) nodeCanArrangeByAppCategory;
@property (TB,R,N) nodeCanArrangeByDateLastOpened;
@property (TB,R,N) nodeCanArrangeByDateAdded;
@property (TB,R,N) nodeCanArrangeByDateModified;
@property (TB,R,N) nodeCanArrangeByDateCreated;
@property (TB,R,N) nodeCanArrangeBySize;
@property (TB,R,N) nodeCanArrangeByLabel;
@property (TB,R,N) nodeCanArrangeByVolume;
@property (TB,R,N) nodeCanArrange;
@property (TB,R,N) sortByNoneSupported;
@property (TB,R,N) nodeCanSort;
@property (Td,N,V_iconViewIconSize) iconViewIconSize;
@property (Td,R,N) iconViewMaxIconSize;
@property (Td,R,N) iconViewMinIconSize;
@property (Td,N,V_iconViewGridSpacing) iconViewGridSpacing;
@property (T{CGPoint=dd},N,V_iconViewGridOffset) iconViewGridOffset;
@property (Td,N,V_iconViewTextSize) iconViewTextSize;
@property (TB,N,V_iconViewLabelOnBottom) iconViewLabelOnBottom;
@property (TB,N,V_iconViewShowItemInfo) iconViewShowItemInfo;
@property (TB,N,V_iconViewShowIconPreview) iconViewShowIconPreview;
@property (Ti,N,V_iconViewArrangeBy) iconViewArrangeBy;
@property (Ti,N,V_iconViewBackgroundType) iconViewBackgroundType;
@property (TB,N,V_iconViewHideColorWell) iconViewHideColorWell;
@property (T@"NSColor",&,D,N) iconViewBackgroundColor;
@property (TB,N,V_iconViewHideImageWell) iconViewHideImageWell;
@property (T@"NSImage",&,D,N) iconViewBackgroundImage;
@property (T{CGPoint=dd},N,V_iconViewScrollPosition) iconViewScrollPosition;
@property (Td,N,V_listViewIconSize) listViewIconSize;
@property (Td,N,V_listViewTextSize) listViewTextSize;
@property (TB,N,V_listViewShowDateModified) listViewShowDateModified;
@property (TB,N,V_listViewShowDateCreated) listViewShowDateCreated;
@property (TB,N,V_listViewShowDateLastOpened) listViewShowDateLastOpened;
@property (TB,N,V_listViewShowDateAdded) listViewShowDateAdded;
@property (TB,N,V_listViewShowSize) listViewShowSize;
@property (TB,N,V_listViewShowKind) listViewShowKind;
@property (TB,N,V_listViewShowVersion) listViewShowVersion;
@property (TB,N,V_listViewShowComments) listViewShowComments;
@property (TB,N,V_listViewShowLabel) listViewShowLabel;
@property (TB,N,V_listViewShowICloudStatus) listViewShowICloudStatus;
@property (TB,N,V_listViewUseRelativeDates) listViewUseRelativeDates;
@property (TB,N) listViewCalculateAllSizes;
@property (TB,N,V_listViewShowIconPreview) listViewShowIconPreview;
@property (Ti,D,N) listViewSortColumn;
@property (TB,N,V_listViewSortOrderAscending) listViewSortOrderAscending;
@property (T@"NSDictionary",C,D,N) listViewColumnSettings;
@property (T{CGPoint=dd},N,V_listViewScrollPosition) listViewScrollPosition;
@property (TB,N,V_userHasChangedListViewSort) userHasChangedListViewSort;
@property (Td,D,N) columnViewTextSize;
@property (Td,D,N) columnViewPreferredColumnWidth;
@property (TB,D,N) columnViewShowIcons;
@property (TB,D,N) columnViewShowIconPreview;
@property (TB,D,N) columnViewShowPreviewColumn;
@property (Ti,D,N) columnViewArrangeBy;
@property (TB,R,D,N) canBeSortedByName;
@property (TB,R,D,N) canBeSortedByNone;
@property (TB,R,D,N) canBeSortedBySnapToGrid;
@property (TB,R,D,N) canBeSortedByDate;
@property (TB,R,D,N) canBeSortedByDateAdded;
@property (TB,R,D,N) canBeSortedBySize;
@property (TB,R,D,N) canBeSortedByKind;
@property (TB,R,D,N) canBeSortedByLabel;
@property (TB,R,D,N) canBeSortedByICloudStatus;

/* class methods */
+[FI_TNodeViewSettings keyPathsForValuesAffectingShowDefaultsButton];
+[FI_TNodeViewSettings keyPathsForValuesAffectingNodeCustomViewStyleIndex];
+[FI_TNodeViewSettings keyPathsForValuesAffectingNodeHasCustomViewStyle];
+[FI_TNodeViewSettings keyPathsForValuesAffectingBrowseWithCustomViewStyle];
+[FI_TNodeViewSettings settingsForNode:];
+[FI_TNodeViewSettings setNodeHasCustomViewStyle:];
+[FI_TNodeViewSettings renameTagViewSettings:to:];
+[FI_TNodeViewSettings deleteTagViewSettings:];
+[FI_TNodeViewSettings settingsDictionaryFromPrefsForName:];
+[FI_TNodeViewSettings setSettingsDictionaryInPrefs:forName:];
+[FI_TNodeViewSettings viewStyleFromPrefsForName:];
+[FI_TNodeViewSettings setViewStyleInPrefs:forName:];
+[FI_TNodeViewSettings keyPathsForValuesAffectingGroupBy];
+[FI_TNodeViewSettings keyPathsForValuesAffectingIsSearch];
+[FI_TNodeViewSettings keyPathsForValuesAffectingIsAirDrop];
+[FI_TNodeViewSettings keyPathsForValuesAffectingIsDesktop];
+[FI_TNodeViewSettings keyPathsForValuesAffectingCanBeSortedByName];
+[FI_TNodeViewSettings keyPathsForValuesAffectingCanBeSortedByNone];
+[FI_TNodeViewSettings keyPathsForValuesAffectingCanBeSortedBySnapToGrid];
+[FI_TNodeViewSettings keyPathsForValuesAffectingCanBeSortedByDate];
+[FI_TNodeViewSettings keyPathsForValuesAffectingCanBeSortedBySize];
+[FI_TNodeViewSettings keyPathsForValuesAffectingCanBeSortedByKind];
+[FI_TNodeViewSettings keyPathsForValuesAffectingCanBeSortedByLabel];
+[FI_TNodeViewSettings keyPathsForValuesAffectingCanBeByICloudStatus];
+[FI_TNodeViewSettings columnViewArrangeByForNode:];
+[FI_TNodeViewSettings iconViewArrangeByForSortBy:];
+[FI_TNodeViewSettings sortByForIconViewArrangeBy:];
+[FI_TNodeViewSettings listViewColumnIdentifierForProperty:];
+[FI_TNodeViewSettings columnViewArrangeByForSortBy:];
+[FI_TNodeViewSettings sortByForColumnViewArrangeBy:];

/* instance methods */
-[FI_TNodeViewSettings loadCustomViewStyle];
-[FI_TNodeViewSettings saveBrowseWithCustomViewStyle:];
-[FI_TNodeViewSettings refreshIconViewSettings];
-[FI_TNodeViewSettings refreshListViewSettings];
-[FI_TNodeViewSettings refreshColumnViewSettings];
-[FI_TNodeViewSettings refreshSettings:];
-[FI_TNodeViewSettings initWithNode:];
-[FI_TNodeViewSettings init];
-[FI_TNodeViewSettings setIsAppCentric:];
-[FI_TNodeViewSettings browseWithCustomViewStyle];
-[FI_TNodeViewSettings setBrowseWithCustomViewStyle:];
-[FI_TNodeViewSettings customViewStyle];
-[FI_TNodeViewSettings setCustomViewStyle:];
-[FI_TNodeViewSettings setNodeHasCustomViewStyle:];
-[FI_TNodeViewSettings nodeHasCustomViewStyle];
-[FI_TNodeViewSettings setNodeCanHaveCustomViewStyle:];
-[FI_TNodeViewSettings nodeCanHaveCustomViewStyle];
-[FI_TNodeViewSettings nodeCustomViewStyleIndex];
-[FI_TNodeViewSettings setNodeCustomViewStyleIndex:];
-[FI_TNodeViewSettings showGroupByPopup];
-[FI_TNodeViewSettings isGrouping];
-[FI_TNodeViewSettings groupBy];
-[FI_TNodeViewSettings setGroupBy:];
-[FI_TNodeViewSettings updateIconViewArrangeByAfterGroupByChange];
-[FI_TNodeViewSettings isValidSortBy:];
-[FI_TNodeViewSettings sortBy];
-[FI_TNodeViewSettings setSortBy:];
-[FI_TNodeViewSettings arrangeBy];
-[FI_TNodeViewSettings setArrangeBy:];
-[FI_TNodeViewSettings nodeCanArrangeByName];
-[FI_TNodeViewSettings nodeCanArrangeByKind];
-[FI_TNodeViewSettings nodeCanArrangeByTags];
-[FI_TNodeViewSettings nodeCanArrangeByApplication];
-[FI_TNodeViewSettings nodeCanArrangeByAppCategory];
-[FI_TNodeViewSettings nodeCanArrangeByDateLastOpened];
-[FI_TNodeViewSettings nodeCanArrangeByDateAdded];
-[FI_TNodeViewSettings nodeCanArrangeByDateModified];
-[FI_TNodeViewSettings nodeCanArrangeByDateCreated];
-[FI_TNodeViewSettings nodeCanArrangeBySize];
-[FI_TNodeViewSettings nodeCanArrangeByLabel];
-[FI_TNodeViewSettings nodeCanArrangeByVolume];
-[FI_TNodeViewSettings sortByNoneSupported];
-[FI_TNodeViewSettings nodeCanArrange];
-[FI_TNodeViewSettings nodeCanSort];
-[FI_TNodeViewSettings isAllMyFilesTarget];
-[FI_TNodeViewSettings saveIconViewSettings];
-[FI_TNodeViewSettings saveListViewSettings];
-[FI_TNodeViewSettings checkIfUsingDefaultSettings];
-[FI_TNodeViewSettings viewStyle];
-[FI_TNodeViewSettings setViewStyle:];
-[FI_TNodeViewSettings viewStyleForOptionsPane:];
-[FI_TNodeViewSettings setViewStyleForViewOptions:];
-[FI_TNodeViewSettings viewStyleForViewOptions];
-[FI_TNodeViewSettings windowName];
-[FI_TNodeViewSettings setWindowName:];
-[FI_TNodeViewSettings isSearch];
-[FI_TNodeViewSettings disabledViewOptionsForTarget];
-[FI_TNodeViewSettings isDesktop];
-[FI_TNodeViewSettings showDefaultsButton];
-[FI_TNodeViewSettings restoreToDefaults];
-[FI_TNodeViewSettings useAsDefaults];
-[FI_TNodeViewSettings setIconViewIconSize:];
-[FI_TNodeViewSettings iconViewMaxIconSize];
-[FI_TNodeViewSettings iconViewMinIconSize];
-[FI_TNodeViewSettings setIconViewGridSpacing:];
-[FI_TNodeViewSettings setIconViewGridOffset:];
-[FI_TNodeViewSettings setIconViewTextSize:];
-[FI_TNodeViewSettings setIconViewLabelOnBottom:];
-[FI_TNodeViewSettings setIconViewShowItemInfo:];
-[FI_TNodeViewSettings setIconViewShowIconPreview:];
-[FI_TNodeViewSettings setIconViewArrangeBy:];
-[FI_TNodeViewSettings iconViewArrangeBy];
-[FI_TNodeViewSettings setIconViewBackgroundType:];
-[FI_TNodeViewSettings iconViewBackgroundType];
-[FI_TNodeViewSettings iconViewBackgroundColor];
-[FI_TNodeViewSettings setIconViewBackgroundColor:];
-[FI_TNodeViewSettings iconViewBackgroundImage];
-[FI_TNodeViewSettings setIconViewBackgroundImage:];
-[FI_TNodeViewSettings iconViewBackgroundImageNode];
-[FI_TNodeViewSettings setIconViewBackgroundImageNode:];
-[FI_TNodeViewSettings setIconViewScrollPosition:];
-[FI_TNodeViewSettings setListViewIconSize:];
-[FI_TNodeViewSettings setListViewTextSize:];
-[FI_TNodeViewSettings setListViewShowIconPreview:];
-[FI_TNodeViewSettings setListViewShowDateModified:];
-[FI_TNodeViewSettings setListViewShowICloudStatus:];
-[FI_TNodeViewSettings setListViewShowDateCreated:];
-[FI_TNodeViewSettings setListViewShowDateAdded:];
-[FI_TNodeViewSettings setListViewShowDateLastOpened:];
-[FI_TNodeViewSettings setListViewShowSize:];
-[FI_TNodeViewSettings setListViewShowKind:];
-[FI_TNodeViewSettings setListViewShowVersion:];
-[FI_TNodeViewSettings setListViewShowComments:];
-[FI_TNodeViewSettings setListViewShowLabel:];
-[FI_TNodeViewSettings setListViewUseRelativeDates:];
-[FI_TNodeViewSettings setListViewCalculateAllSizes:];
-[FI_TNodeViewSettings listViewCalculateAllSizes];
-[FI_TNodeViewSettings setColumnWidth:forColumn:];
-[FI_TNodeViewSettings setColumnWidth:forColumnByProp:];
-[FI_TNodeViewSettings widthForColumn:];
-[FI_TNodeViewSettings setColumnVisibility:visible:];
-[FI_TNodeViewSettings columnVisibility:];
-[FI_TNodeViewSettings addSpotlightListViewColumn:];
-[FI_TNodeViewSettings widthForColumnByProperty:];
-[FI_TNodeViewSettings setColumnsOrder:];
-[FI_TNodeViewSettings columnPropertiesInOrder];
-[FI_TNodeViewSettings indexForColumn:];
-[FI_TNodeViewSettings indexForColumnByProperty:];
-[FI_TNodeViewSettings columnPropertyAtIndex:];
-[FI_TNodeViewSettings columnCount];
-[FI_TNodeViewSettings columnSortOrderAscending:];
-[FI_TNodeViewSettings setColumnSortOrderAscending:ascending:];
-[FI_TNodeViewSettings listViewSortColumn];
-[FI_TNodeViewSettings setListViewSortColumn:];
-[FI_TNodeViewSettings listViewColumnSettings];
-[FI_TNodeViewSettings setListViewColumnSettings:];
-[FI_TNodeViewSettings setListViewScrollPosition:];
-[FI_TNodeViewSettings setUserHasChangedListViewSort:];
-[FI_TNodeViewSettings backgroundType];
-[FI_TNodeViewSettings setBackgroundType];
-[FI_TNodeViewSettings canBeSortedByName];
-[FI_TNodeViewSettings canBeSortedByNone];
-[FI_TNodeViewSettings canBeSortedBySnapToGrid];
-[FI_TNodeViewSettings canBeSortedByDate];
-[FI_TNodeViewSettings canBeSortedByDateAdded];
-[FI_TNodeViewSettings canBeSortedBySize];
-[FI_TNodeViewSettings canBeSortedByKind];
-[FI_TNodeViewSettings canBeSortedByLabel];
-[FI_TNodeViewSettings canBeSortedByICloudStatus];
-[FI_TNodeViewSettings saveColumnViewSettings];
-[FI_TNodeViewSettings columnViewTextSize];
-[FI_TNodeViewSettings setColumnViewTextSize:];
-[FI_TNodeViewSettings columnViewPreferredColumnWidth];
-[FI_TNodeViewSettings setColumnViewPreferredColumnWidth:];
-[FI_TNodeViewSettings columnViewShowIcons];
-[FI_TNodeViewSettings setColumnViewShowIcons:];
-[FI_TNodeViewSettings columnViewShowIconPreview];
-[FI_TNodeViewSettings setColumnViewShowIconPreview:];
-[FI_TNodeViewSettings columnViewShowPreviewColumn];
-[FI_TNodeViewSettings setColumnViewShowPreviewColumn:];
-[FI_TNodeViewSettings columnViewArrangeBy];
-[FI_TNodeViewSettings setColumnViewArrangeBy:];
-[FI_TNodeViewSettings node];
-[FI_TNodeViewSettings isLinen];
-[FI_TNodeViewSettings setIsLinen:];
-[FI_TNodeViewSettings isAppCentric];
-[FI_TNodeViewSettings refreshing];
-[FI_TNodeViewSettings setRefreshing:];
-[FI_TNodeViewSettings settingsChanged];
-[FI_TNodeViewSettings setSettingsChanged:];
-[FI_TNodeViewSettings iconViewIconSize];
-[FI_TNodeViewSettings iconViewGridSpacing];
-[FI_TNodeViewSettings iconViewGridOffset];
-[FI_TNodeViewSettings iconViewTextSize];
-[FI_TNodeViewSettings iconViewLabelOnBottom];
-[FI_TNodeViewSettings iconViewShowItemInfo];
-[FI_TNodeViewSettings iconViewShowIconPreview];
-[FI_TNodeViewSettings iconViewHideColorWell];
-[FI_TNodeViewSettings setIconViewHideColorWell:];
-[FI_TNodeViewSettings iconViewHideImageWell];
-[FI_TNodeViewSettings setIconViewHideImageWell:];
-[FI_TNodeViewSettings iconViewScrollPosition];
-[FI_TNodeViewSettings listViewIconSize];
-[FI_TNodeViewSettings listViewTextSize];
-[FI_TNodeViewSettings listViewShowDateModified];
-[FI_TNodeViewSettings listViewShowDateCreated];
-[FI_TNodeViewSettings listViewShowDateLastOpened];
-[FI_TNodeViewSettings listViewShowDateAdded];
-[FI_TNodeViewSettings listViewShowSize];
-[FI_TNodeViewSettings listViewShowKind];
-[FI_TNodeViewSettings listViewShowVersion];
-[FI_TNodeViewSettings listViewShowComments];
-[FI_TNodeViewSettings listViewShowLabel];
-[FI_TNodeViewSettings listViewShowICloudStatus];
-[FI_TNodeViewSettings listViewUseRelativeDates];
-[FI_TNodeViewSettings listViewShowIconPreview];
-[FI_TNodeViewSettings listViewSortOrderAscending];
-[FI_TNodeViewSettings setListViewSortOrderAscending:];
-[FI_TNodeViewSettings listViewScrollPosition];
-[FI_TNodeViewSettings userHasChangedListViewSort];

@end

@interface FI_TNodesAndValues : NSObject <NSCopying> {
    /* instance variables */
    {unordered_map<TFENode, TNSRef<NSObject, void>, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<std::__1::pair<const TFENode, TNSRef<NSObject, void> > > >="__table_"{__hash_table<std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, std::__1::hash<TFENode>, true>, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, std::__1::equal_to<TFENode>, true>, std::__1::allocator<std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> > > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TFENode, std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, std::__1::hash<TFENode>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TFENode, std::__1::__hash_value_type<TFENode, TNSRef<NSObject, void> >, std::__1::equal_to<TFENode>, true> >="__value_"f}}} _values;
    {shared_ptr<const std::__1::unordered_set<TFENode, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<TFENode> > >="__ptr_"^{unordered_set<TFENode, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<TFENode> >}"__cntrl_"^{__shared_weak_count}} _allNodes;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _attribute;
    B _forPreview;
    {TNSRef<FI_TNodesAndValues, void>="fRef"@"FI_TNodesAndValues"} _masterValues;
    B _isMasterAttribute;
    B _hasNumericValues;
    B _hasDateValues;
    B _canBeRanged;
    B _canBeTotaled;
    B _canBeAveraged;
    B _dirty;
    {TNSRef<NSObject, void>="fRef"@"NSObject"} _lowest;
    {TNSRef<NSObject, void>="fRef"@"NSObject"} _highest;
    d _total;
    {unordered_map<TNSRef<NSObject, void>, unsigned long, std::__1::hash<TNSRef<NSObject, void> >, std::__1::equal_to<TNSRef<NSObject, void> >, std::__1::allocator<std::__1::pair<const TNSRef<NSObject, void>, unsigned long> > >="__table_"{__hash_table<std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, std::__1::__unordered_map_hasher<TNSRef<NSObject, void>, std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, std::__1::hash<TNSRef<NSObject, void> >, true>, std::__1::__unordered_map_equal<TNSRef<NSObject, void>, std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, std::__1::equal_to<TNSRef<NSObject, void> >, true>, std::__1::allocator<std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long> > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TNSRef<NSObject, void>, std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, std::__1::hash<TNSRef<NSObject, void> >, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TNSRef<NSObject, void>, std::__1::__hash_value_type<TNSRef<NSObject, void>, unsigned long>, std::__1::equal_to<TNSRef<NSObject, void> >, true> >="__value_"f}}} _uniqueValueCounts;
    {vector<std::__1::pair<TNSRef<NSObject, void>, unsigned long>, std::__1::allocator<std::__1::pair<TNSRef<NSObject, void>, unsigned long> > >="__begin_"^{pair<TNSRef<NSObject, void>, unsigned long>}"__end_"^{pair<TNSRef<NSObject, void>, unsigned long>}"__end_cap_"{__compressed_pair<std::__1::pair<TNSRef<NSObject, void>, unsigned long> *, std::__1::allocator<std::__1::pair<TNSRef<NSObject, void>, unsigned long> > >="__value_"^{pair<TNSRef<NSObject, void>, unsigned long>}}} _valuesSortedByCount;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _displayString;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _toolTipString;
    {TNSRef<NSDate, void>="fRef"@"NSDate"} _singleDate;
}

/* instance methods */
-[FI_TNodesAndValues initWithAttribute:allNodes:forPreview:];
-[FI_TNodesAndValues initWithAttribute:forPreview:];
-[FI_TNodesAndValues copyWithZone:];
-[FI_TNodesAndValues isEqual:];
-[FI_TNodesAndValues setMasterValues:];
-[FI_TNodesAndValues setIsMasterAttribute];
-[FI_TNodesAndValues setValue:forNode:];
-[FI_TNodesAndValues countNonNil];
-[FI_TNodesAndValues digitsAfterDecimalForAverage];
-[FI_TNodesAndValues digitsAfterDecimalForTotal];
-[FI_TNodesAndValues objectForDisplay];
-[FI_TNodesAndValues displayString];
-[FI_TNodesAndValues toolTipString];
-[FI_TNodesAndValues computeDisplayStringAndToolTip];
-[FI_TNodesAndValues dateSpanSeconds];
-[FI_TNodesAndValues dateRangeSummaryString];
-[FI_TNodesAndValues averageString];
-[FI_TNodesAndValues totalString];
-[FI_TNodesAndValues computeToolTipStringAsAllUniqueValues];
-[FI_TNodesAndValues uniqueValuesAndCountsStringUpTo:onSeparateLines:lineLimit:];
-[FI_TNodesAndValues rangeString];
-[FI_TNodesAndValues dateInterval];
-[FI_TNodesAndValues count];
-[FI_TNodesAndValues analyze];

@end

@interface FI_TNonAccessibleButton : FI_TButton

/* class methods */
+[FI_TNonAccessibleButton cellClass];

@end

@interface FI_TNonAccessibleButtonCell : FI_TButtonCell

/* instance methods */
-[FI_TNonAccessibleButtonCell accessibilityIsIgnored];

@end

@interface FI_TNotificationCenterObserverGlue : NSObject {
    /* instance variables */
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _invokeSimple;
    {function<void (NSNotification *)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void (NSNotification *)>}} _invokeWithNote;
}

/* instance methods */
-[FI_TNotificationCenterObserverGlue initSimple:];
-[FI_TNotificationCenterObserverGlue initWithNote:];
-[FI_TNotificationCenterObserverGlue invoke:];

@end

@interface FI_TNotifyingSliderCell : NSSliderCell

/* instance methods */
-[FI_TNotifyingSliderCell stopTracking:at:inView:mouseIsUp:];
-[FI_TNotifyingSliderCell startTrackingAt:inView:];

@end

@interface FI_TOperationSheetClient : NSObject <TStdAlertSheetClientProtocol> {
    /* instance variables */
    {function<std::__1::shared_ptr<TUndoableAction> ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<std::__1::shared_ptr<TUndoableAction> ()>}} _nextStep;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _cancel;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TOperationSheetClient clientWithNextStep:cancel:];

/* instance methods */
-[FI_TOperationSheetClient stdAlertSheetOKButtonPressed];
-[FI_TOperationSheetClient stdAlertSheetCancelButtonPressed];

@end

@interface FI_TOutlineView : NSOutlineView {
    /* instance variables */
    c _acceptsFirstMouse;
}

@property (Tc,V_acceptsFirstMouse) acceptsFirstMouse;
@property (TB,D) autoforwardsScrollWheelEvents;
@property (TQ,D) controlSize;

/* instance methods */
-[FI_TOutlineView initWithFrame:];
-[FI_TOutlineView initWithCoder:];
-[FI_TOutlineView awakeFromNib];
-[FI_TOutlineView initCommon];
-[FI_TOutlineView awakeCommon];
-[FI_TOutlineView acceptsFirstMouse:];
-[FI_TOutlineView autoforwardsScrollWheelEvents];
-[FI_TOutlineView setAutoforwardsScrollWheelEvents:];
-[FI_TOutlineView controlSize];
-[FI_TOutlineView setControlSize:];
-[FI_TOutlineView addTableColumn:];
-[FI_TOutlineView _windowChangedKeyState];
-[FI_TOutlineView drawRect:];
-[FI_TOutlineView acceptsFirstMouse];
-[FI_TOutlineView setAcceptsFirstMouse:];

@end

@interface FI_TOutlineViewController : FI_IBaseTableViewController <NSOutlineViewDelegate>

@property (T@"FI_TOutlineViewDataSource",R,&,D) dataSource;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TOutlineViewController viewLoaded];
-[FI_TOutlineViewController dealloc];
-[FI_TOutlineViewController dataSourceClass];
-[FI_TOutlineViewController dataSource];
-[FI_TOutlineViewController outlineView];
-[FI_TOutlineViewController outlineViewNoLoad];
-[FI_TOutlineViewController setView:];
-[FI_TOutlineViewController outlineView:selectionIndexesForProposedSelection:];
-[FI_TOutlineViewController outlineViewItemDidCollapse:];
-[FI_TOutlineViewController outlineViewItemDidExpand:];

@end

@interface FI_TOutlineViewDataSource : NSTreeController <NSOutlineViewDataSource> {
    /* instance variables */
    {TNSWeakPtr<FI_TOutlineView, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakOutlineView;
    {vector<TKeyValueBinder, std::__1::allocator<TKeyValueBinder> >="__begin_"^{TKeyValueBinder}"__end_"^{TKeyValueBinder}"__end_cap_"{__compressed_pair<TKeyValueBinder *, std::__1::allocator<TKeyValueBinder> >="__value_"^{TKeyValueBinder}}} _keyValueBinders;
}

@property (T@"FI_TOutlineView",W,D,N) outlineView;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TOutlineViewDataSource initWithContent:];
-[FI_TOutlineViewDataSource initWithCoder:];
-[FI_TOutlineViewDataSource awakeFromNib];
-[FI_TOutlineViewDataSource initCommon];
-[FI_TOutlineViewDataSource awakeCommon];
-[FI_TOutlineViewDataSource dealloc];
-[FI_TOutlineViewDataSource outlineView];
-[FI_TOutlineViewDataSource setOutlineView:];
-[FI_TOutlineViewDataSource bindToTableColumn:];
-[FI_TOutlineViewDataSource unbindFromTableColumn:];
-[FI_TOutlineViewDataSource clear];
-[FI_TOutlineViewDataSource flattenedContent];
-[FI_TOutlineViewDataSource outlineView:validateDrop:proposedItem:proposedChildIndex:];
-[FI_TOutlineViewDataSource outlineView:acceptDrop:item:childIndex:];

@end

@interface FI_TOutlineViewItem : FI_TTableViewItem {
    /* instance variables */
    {TNSRef<NSMutableArray, void>="fRef"@"NSMutableArray"} _children;
    B _isLeaf;
}

@property (T@"NSArray",R,&,D,N) children;
@property (TB,V_isLeaf) isLeaf;

/* instance methods */
-[FI_TOutlineViewItem init];
-[FI_TOutlineViewItem copyWithZone:];
-[FI_TOutlineViewItem children];
-[FI_TOutlineViewItem flattenedChildren];
-[FI_TOutlineViewItem isLeaf];
-[FI_TOutlineViewItem setIsLeaf:];

@end

@interface FI_TPathBarController : FI_TViewController <TPathControlDelegate, TNodeObserverProtocol, NSMenuDelegate, TMarkTornDown> {
    /* instance variables */
    @"FI_TPathControl" _pathControl;
    {shared_ptr<TNodeObserverCocoaBridge>="__ptr_"^{TNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _nodeObserver;
    {TNSWeakPtr<FI_TBrowserContainerController, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _containerController;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _commonPathVector;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _observedSelection;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _backingPropertiesChangedObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _effectiveAppearanceObserver;
    {TNSWeakPtr<FI_TRunAfterHelper, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _refreshToken;
    B tornDown;
}

@property (T@"FI_TBrowserContainerController",R,W) containerController;
@property (TB,GisTornDown,VtornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TPathBarController defaultPathBarHeight];

/* instance methods */
-[FI_TPathBarController initWithContainerController:];
-[FI_TPathBarController initCommon];
-[FI_TPathBarController dealloc];
-[FI_TPathBarController viewLoaded];
-[FI_TPathBarController aboutToTearDown];
-[FI_TPathBarController containerController];
-[FI_TPathBarController clearObservedSelection];
-[FI_TPathBarController clearCommonPathNodes];
-[FI_TPathBarController updatePathComponents];
-[FI_TPathBarController preflightSelection:commonParent:];
-[FI_TPathBarController commonPathForNode:andSelection:];
-[FI_TPathBarController setTarget:selection:];
-[FI_TPathBarController updateSelection:forceUpdate:];
-[FI_TPathBarController nodeForCell:];
-[FI_TPathBarController nodeInPathBar:forLocation:];
-[FI_TPathBarController pathControlDoubleClick:];
-[FI_TPathBarController refresh];
-[FI_TPathBarController scheduleUpdate];
-[FI_TPathBarController nodeObserver:nodeChanged:inObservedNode:property:];
-[FI_TPathBarController nodeObserver:nodeDeleted:fromObservedNode:];
-[FI_TPathBarController isTornDown];
-[FI_TPathBarController setTornDown:];

@end

@interface FI_TPathCell : NSPathCell

/* class methods */
+[FI_TPathCell pathComponentCellClass];

@end

@interface FI_TPathComponentCell : NSPathComponentCell {
    /* instance variables */
    {TNSWeakPtr<NSObject<TPathControlDelegate>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
}

@property (T@"NSObject<TPathControlDelegate>",W,D) delegate;

/* instance methods */
-[FI_TPathComponentCell delegate];
-[FI_TPathComponentCell setDelegate:];
-[FI_TPathComponentCell URL];
-[FI_TPathComponentCell accessibilityActionNames];

@end

@interface FI_TPathControl : NSPathControl

@property (T@"NSObject<TPathControlDelegate>",W,D) delegate;

/* class methods */
+[FI_TPathControl cellClass];

/* instance methods */
-[FI_TPathControl canBecomeKeyView];
-[FI_TPathControl acceptsFirstResponder];
-[FI_TPathControl delegate];
-[FI_TPathControl setDelegate:];
-[FI_TPathControl menuForEvent:];
-[FI_TPathControl viewDidChangeBackingProperties];

@end

@interface FI_TPieChartProgressLayer : FI_TCircularProgressLayer

/* instance methods */
-[FI_TPieChartProgressLayer drawInContext:];

@end

@interface FI_TPlugInManager : NSObject

/* class methods */
+[FI_TPlugInManager initializePlugIns];
+[FI_TPlugInManager removeFromPendingExtensionUUIDs:];
+[FI_TPlugInManager synchronizeWithDiscoveredExtensions:error:];
+[FI_TPlugInManager extensionIsReady:];
+[FI_TPlugInManager tearDownOneExtension:];
+[FI_TPlugInManager tearDownPlugIns];
+[FI_TPlugInManager hostForExtensionUUID:];
+[FI_TPlugInManager hostForExtensionIdentifier:];
+[FI_TPlugInManager hostForExtension:];
+[FI_TPlugInManager openContainer:];
+[FI_TPlugInManager closeContainer:];
+[FI_TPlugInManager badgeSizeForIconSize:];
+[FI_TPlugInManager badgeImageForNode:size:];
+[FI_TPlugInManager badgeLabelForNode:];
+[FI_TPlugInManager getBadgeImage:label:forNode:size:];
+[FI_TPlugInManager badgeImageAndLabelForNode:size:];
+[FI_TPlugInManager badgeImageExistsForNode:];
+[FI_TPlugInManager computeMenuItemsForTarget:selectedItems:context:result:];
+[FI_TPlugInManager plugIn:managesNodes:target:];
+[FI_TPlugInManager computeMenuItemsForPlugIn:target:selectedItems:context:result:];
+[FI_TPlugInManager sidebarIconForFolder:];
+[FI_TPlugInManager scheduleWritingExtensionDirectoryMap];

@end

@interface FI_TPlusMinusButtonCell : NSButtonCell

/* instance methods */
-[FI_TPlusMinusButtonCell accessibilityAttributeNames];
-[FI_TPlusMinusButtonCell accessibilityAttributeValue:];

@end

@interface FI_TPopUpButton : NSPopUpButton {
    /* instance variables */
    c _acceptsFirstMouse;
    {TriStateBool="fState"i} _isEnabledCacheWhenNotKey;
    B _isInsideWindowChangedKeyState;
    d _widthPadding;
}

@property (Tc,V_acceptsFirstMouse) acceptsFirstMouse;
@property (Td,N,V_widthPadding) widthPadding;

/* instance methods */
-[FI_TPopUpButton initWithFrame:];
-[FI_TPopUpButton initWithCoder:];
-[FI_TPopUpButton awakeFromNib];
-[FI_TPopUpButton initCommon];
-[FI_TPopUpButton awakeCommon];
-[FI_TPopUpButton acceptsFirstMouse:];
-[FI_TPopUpButton setEnabled:];
-[FI_TPopUpButton _windowChangedKeyState];
-[FI_TPopUpButton intrinsicContentSize];
-[FI_TPopUpButton acceptsFirstMouse];
-[FI_TPopUpButton setAcceptsFirstMouse:];
-[FI_TPopUpButton widthPadding];
-[FI_TPopUpButton setWidthPadding:];

@end

@interface FI_TPopUpButtonCell : NSPopUpButtonCell

@end

@interface FI_TPopover : NSPopover

/* instance methods */
-[FI_TPopover showRelativeToRect:ofView:preferredEdge:];
-[FI_TPopover positioningWindow];
-[FI_TPopover updatePreferredEdge];

@end

@interface FI_TPopoverContentSubview : FI_TUpdateLayerView {
    /* instance variables */
    {TNSRef<NSView, void>="fRef"@"NSView"} _view;
    {TNSRef<NSBox, void>="fRef"@"NSBox"} _separator;
}

/* instance methods */
-[FI_TPopoverContentSubview initWithView:];
-[FI_TPopoverContentSubview view];
-[FI_TPopoverContentSubview addSeparator];
-[FI_TPopoverContentSubview removeSeparator];

@end

@interface FI_TPopoverContentViewController : FI_TViewController {
    /* instance variables */
    {TNSWeakPtr<FI_TPopoverController, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakPopoverController;
    @"NSStackView" _stackView;
    {TNSRef<NSLayoutConstraint, void>="fRef"@"NSLayoutConstraint"} _widthConstraint;
}

@property (T@"FI_TPopoverController",R,W,N) popoverController;
@property (Td,D) width;

/* instance methods */
-[FI_TPopoverContentViewController width];
-[FI_TPopoverContentViewController setWidth:];
-[FI_TPopoverContentViewController popoverController];
-[FI_TPopoverContentViewController setPopoverController:];
-[FI_TPopoverContentViewController performClose:];
-[FI_TPopoverContentViewController keyDown:];
-[FI_TPopoverContentViewController addSubview:];
-[FI_TPopoverContentViewController removeSubview:];

@end

@interface FI_TPopoverController : NSObject <NSPopoverDelegate, TMarkTornDown> {
    /* instance variables */
    @"FI_TPopoverContentViewController" _contentViewController;
    @"FI_TPopover" _popover;
    {TNSRef<NSArray, void>="fRef"@"NSArray"} _topLevelNibObjects;
    {TNSRef<FI_TPopoverController, void>="fRef"@"FI_TPopoverController"} _selfReference;
    B tornDown;
}

@property (T@"FI_TPopover",R,&,N,V_popover) popover;
@property (TB,R,D,N) isShown;
@property (Tq,D,N) behavior;
@property (T@"NSAppearance",&,N) appearance;
@property (TB,D,N) releasedWhenClosed;
@property (Td,D,N) width;
@property (TB,GisTornDown,VtornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TPopoverController initWithWidth:];
-[FI_TPopoverController init];
-[FI_TPopoverController dealloc];
-[FI_TPopoverController aboutToTearDown];
-[FI_TPopoverController addSubview:];
-[FI_TPopoverController removeSubview:];
-[FI_TPopoverController showPopoverRelativeToRect:relativeView:preferredEdge:];
-[FI_TPopoverController closePopover];
-[FI_TPopoverController popoverWillClose:];
-[FI_TPopoverController isShown];
-[FI_TPopoverController behavior];
-[FI_TPopoverController setBehavior:];
-[FI_TPopoverController releasedWhenClosed];
-[FI_TPopoverController setReleasedWhenClosed:];
-[FI_TPopoverController appearance];
-[FI_TPopoverController setAppearance:];
-[FI_TPopoverController width];
-[FI_TPopoverController setWidth:];
-[FI_TPopoverController popover];
-[FI_TPopoverController isTornDown];
-[FI_TPopoverController setTornDown:];

@end

@interface FI_TPrefsObserverBridge : NSObject <TMarkTornDown> {
    /* instance variables */
    ^{IPrefsObserver=^^?{TNSRef<FI_TPrefsObserverBridge, void>=@}} _observer;
    {map<TString, TNotificationCenterObserver, std::__1::less<TString>, std::__1::allocator<std::__1::pair<const TString, TNotificationCenterObserver> > >="__tree_"{__tree<std::__1::__value_type<TString, TNotificationCenterObserver>, std::__1::__map_value_compare<TString, std::__1::__value_type<TString, TNotificationCenterObserver>, std::__1::less<TString>, true>, std::__1::allocator<std::__1::__value_type<TString, TNotificationCenterObserver> > >="__begin_node_"^{__tree_end_node<std::__1::__tree_node_base<void *> *>}"__pair1_"{__compressed_pair<std::__1::__tree_end_node<std::__1::__tree_node_base<void *> *>, std::__1::allocator<std::__1::__tree_node<std::__1::__value_type<TString, TNotificationCenterObserver>, void *> > >="__value_"{__tree_end_node<std::__1::__tree_node_base<void *> *>="__left_"^{__tree_node_base<void *>}}}"__pair3_"{__compressed_pair<unsigned long, std::__1::__map_value_compare<TString, std::__1::__value_type<TString, TNotificationCenterObserver>, std::__1::less<TString>, true> >="__value_"Q}}} _globalKeysToObserverMap;
    {map<UDefaults::RegistryID, TNotificationCenterObserver, std::__1::less<UDefaults::RegistryID>, std::__1::allocator<std::__1::pair<const UDefaults::RegistryID, TNotificationCenterObserver> > >="__tree_"{__tree<std::__1::__value_type<UDefaults::RegistryID, TNotificationCenterObserver>, std::__1::__map_value_compare<UDefaults::RegistryID, std::__1::__value_type<UDefaults::RegistryID, TNotificationCenterObserver>, std::__1::less<UDefaults::RegistryID>, true>, std::__1::allocator<std::__1::__value_type<UDefaults::RegistryID, TNotificationCenterObserver> > >="__begin_node_"^{__tree_end_node<std::__1::__tree_node_base<void *> *>}"__pair1_"{__compressed_pair<std::__1::__tree_end_node<std::__1::__tree_node_base<void *> *>, std::__1::allocator<std::__1::__tree_node<std::__1::__value_type<UDefaults::RegistryID, TNotificationCenterObserver>, void *> > >="__value_"{__tree_end_node<std::__1::__tree_node_base<void *> *>="__left_"^{__tree_node_base<void *>}}}"__pair3_"{__compressed_pair<unsigned long, std::__1::__map_value_compare<UDefaults::RegistryID, std::__1::__value_type<UDefaults::RegistryID, TNotificationCenterObserver>, std::__1::less<UDefaults::RegistryID>, true> >="__value_"Q}}} _regIDsToObserverMap;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _finderPrefsResetObserver;
    B _isTornDown;
}

@property (TB,GisTornDown,V_isTornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TPrefsObserverBridge initWithObserver:];
-[FI_TPrefsObserverBridge aboutToTearDown];
-[FI_TPrefsObserverBridge startObservingRegIDChanges:];
-[FI_TPrefsObserverBridge stopObservingRegIDChanges:];
-[FI_TPrefsObserverBridge finderPrefChanged:];
-[FI_TPrefsObserverBridge startObservingGlobalPrefChanges:];
-[FI_TPrefsObserverBridge stopObservingGlobalPrefChanges:];
-[FI_TPrefsObserverBridge globalPrefChanged:];
-[FI_TPrefsObserverBridge startObservingFinderPrefsResetNotification];
-[FI_TPrefsObserverBridge stopObservingFinderPrefsResetNotification];
-[FI_TPrefsObserverBridge stopObservingAllPrefsChanges];
-[FI_TPrefsObserverBridge isTornDown];
-[FI_TPrefsObserverBridge setTornDown:];

@end

@interface FI_TPreviewOptions : NSObject <TPreviewOptionsGroupSettingsDelegete> {
    /* instance variables */
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _baseUTI;
    {TNSRef<NSSet<NSString *>, void>="fRef"@"NSSet"} _userSelectedKeys;
    {TNSRef<NSArray<NSString *>, void>="fRef"@"NSArray"} _spotlightQueryAttributes;
    {TNSRef<NSArray<NSString *>, void>="fRef"@"NSArray"} _allSpotlightQueryAttributes;
    {TNSRef<NSArray<NSString *>, void>="fRef"@"NSArray"} _orderedDisplayAttributes;
    {TNSRef<NSArray<NSString *>, void>="fRef"@"NSArray"} _allOrderedDisplayAttributes;
    {TNSRef<NSArray<FI_TPreviewOptionsGroup *>, void>="fRef"@"NSArray"} _groupDefinitions;
    {TNSRef<NSArray<FI_TPreviewOptionsGroupSettings *>, void>="fRef"@"NSArray"} _settingsGroups;
    {TNSRef<FI_TPreviewOptionsDynamicGroupSettings, void>="fRef"@"FI_TPreviewOptionsDynamicGroupSettings"} _dynamicGroupSettings;
    B _showQuickActions;
    B _quickActionsSupported;
    {function<void (FI_TPreviewOptions *)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void (FI_TPreviewOptions *)>}} _saveOptionsCallback;
    B _suppressSaving;
    B _editing;
}

@property (T@"NSString",R,&,D,N) baseUTI;
@property (T@"NSSet",R,&,D,N) userSelectedKeys;
@property (TB,R,D,N) allKeysAreSelected;
@property (T@"NSArray",R,&,D,N) spotlightQueryAttributes;
@property (T@"NSArray",R,&,D,N) allSpotlightQueryAttributes;
@property (T@"NSArray",R,&,D,N) orderedDisplayAttributes;
@property (T@"NSArray",R,&,D,N) allOrderedDisplayAttributes;
@property (TB,N,V_showQuickActions) showQuickActions;
@property (TB,R,N,V_quickActionsSupported) quickActionsSupported;
@property (T@"NSArray",R,&,N) groupedSettings;
@property (TB,N,V_suppressSaving) suppressSaving;
@property (TB,N,GisEditing,V_editing) editing;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TPreviewOptions keyPathsForValuesAffectingSpotlightQueryAttributes];
+[FI_TPreviewOptions keyPathsForValuesAffectingOrderedDisplayAttributes];

/* instance methods */
-[FI_TPreviewOptions dealloc];
-[FI_TPreviewOptions initWithBaseUTIString:groups:];
-[FI_TPreviewOptions loadDefaultOptions];
-[FI_TPreviewOptions loadDefaultOptionsFromDictionary:];
-[FI_TPreviewOptions needToSaveGroups];
-[FI_TPreviewOptions optionsToSave];
-[FI_TPreviewOptions setSaveOptionsCallback:];
-[FI_TPreviewOptions saveOptions];
-[FI_TPreviewOptions setUserSelectedKeys:];
-[FI_TPreviewOptions baseUTI];
-[FI_TPreviewOptions userSelectedKeys];
-[FI_TPreviewOptions queryAttributesForSelected:];
-[FI_TPreviewOptions spotlightQueryAttributes];
-[FI_TPreviewOptions allSpotlightQueryAttributes];
-[FI_TPreviewOptions orderedDisplayAttributes];
-[FI_TPreviewOptions allOrderedDisplayAttributes];
-[FI_TPreviewOptions allKeys];
-[FI_TPreviewOptions allKeysAreSelected];
-[FI_TPreviewOptions groupedSettings];
-[FI_TPreviewOptions groupDidChange:];
-[FI_TPreviewOptions setShowQuickActions:];
-[FI_TPreviewOptions updateDynamicGroupSettingsWithItemMetadata:];
-[FI_TPreviewOptions suppressSaving];
-[FI_TPreviewOptions setSuppressSaving:];
-[FI_TPreviewOptions quickActionsSupported];
-[FI_TPreviewOptions showQuickActions];
-[FI_TPreviewOptions isEditing];
-[FI_TPreviewOptions setEditing:];

@end

@interface FI_TPreviewOptionsController : NSObject {
    /* instance variables */
    {unordered_map<TString, TNSRef<FI_TPreviewOptions, void>, std::__1::hash<TString>, std::__1::equal_to<TString>, std::__1::allocator<std::__1::pair<const TString, TNSRef<FI_TPreviewOptions, void> > > >="__table_"{__hash_table<std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, std::__1::__unordered_map_hasher<TString, std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, std::__1::hash<TString>, true>, std::__1::__unordered_map_equal<TString, std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, std::__1::equal_to<TString>, true>, std::__1::allocator<std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> > > >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, void *> *>, std::__1::allocator<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::__unordered_map_hasher<TString, std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, std::__1::hash<TString>, true> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::__unordered_map_equal<TString, std::__1::__hash_value_type<TString, TNSRef<FI_TPreviewOptions, void> >, std::__1::equal_to<TString>, true> >="__value_"f}}} _utiOptionsMap;
    {unique_ptr<TMetadataAvailability, std::__1::default_delete<TMetadataAvailability> >="__ptr_"{__compressed_pair<TMetadataAvailability *, std::__1::default_delete<TMetadataAvailability> >="__value_"^{TMetadataAvailability}}} _metadataSource;
    {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} _cacheLock;
}

/* class methods */
+[FI_TPreviewOptionsController sharedInstance];

/* instance methods */
-[FI_TPreviewOptionsController _init];
-[FI_TPreviewOptionsController optionsForNodes:synchronous:];
-[FI_TPreviewOptionsController optionsForUTI:];
-[FI_TPreviewOptionsController saveOptions:];

@end

@interface FI_TPreviewOptionsDateGroup : FI_TPreviewOptionsGroup

/* class methods */
+[FI_TPreviewOptionsDateGroup defaultGroup];

/* instance methods */
-[FI_TPreviewOptionsDateGroup initWithTitle:];
-[FI_TPreviewOptionsDateGroup hasSpotlightAttributes];
-[FI_TPreviewOptionsDateGroup displayNameForKey:];

@end

@interface FI_TPreviewOptionsDynamicGroup : FI_TPreviewOptionsGroup {
    /* instance variables */
    {vector<TMetadataAttribute, std::__1::allocator<TMetadataAttribute> >="__begin_"^{TMetadataAttribute}"__end_"^{TMetadataAttribute}"__end_cap_"{__compressed_pair<TMetadataAttribute *, std::__1::allocator<TMetadataAttribute> >="__value_"^{TMetadataAttribute}}} _dynamicAttributes;
}

@property (TQ,R,D,N) attributeCount;

/* instance methods */
-[FI_TPreviewOptionsDynamicGroup optionKeys];
-[FI_TPreviewOptionsDynamicGroup addDynamicAttributes:removeAttributes:];
-[FI_TPreviewOptionsDynamicGroup dynamicAttributes];
-[FI_TPreviewOptionsDynamicGroup attributeCount];

@end

@interface FI_TPreviewOptionsDynamicGroupSettings : FI_TPreviewOptionsGroupSettings

/* instance methods */
-[FI_TPreviewOptionsDynamicGroupSettings initWithActiveKeys:];
-[FI_TPreviewOptionsDynamicGroupSettings dynamicGroup];
-[FI_TPreviewOptionsDynamicGroupSettings updateDynamicAttributes:];

@end

@interface FI_TPreviewOptionsGroup : NSObject {
    /* instance variables */
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _title;
    {TNSRef<NSArray<NSString *>, void>="fRef"@"NSArray"} _optionKeys;
    B _hasCompositeKeys;
    {unique_ptr<const std::__1::vector<TMetadataAttribute, std::__1::allocator<TMetadataAttribute> >, std::__1::default_delete<const std::__1::vector<TMetadataAttribute, std::__1::allocator<TMetadataAttribute> > > >="__ptr_"{__compressed_pair<const std::__1::vector<TMetadataAttribute, std::__1::allocator<TMetadataAttribute> > *, std::__1::default_delete<const std::__1::vector<TMetadataAttribute, std::__1::allocator<TMetadataAttribute> > > >="__value_"^{vector<TMetadataAttribute, std::__1::allocator<TMetadataAttribute> >}}} _groupAttributes;
}

@property (T@"NSString",R,&,D,N) title;
@property (T@"NSArray",R,&,D,N) optionKeys;
@property (TB,R,N,V_hasCompositeKeys) hasCompositeKeys;
@property (TB,R,D,N) hasSpotlightAttributes;
@property (T@"NSSet",R,&,D,N) defaultKeys;

/* class methods */
+[FI_TPreviewOptionsGroup groupForTitle:validKeys:];
+[FI_TPreviewOptionsGroup groupForTitle:validKeys:hasCompositeKeys:];

/* instance methods */
-[FI_TPreviewOptionsGroup initWithTitle:validKeys:hasCompositeKeys:];
-[FI_TPreviewOptionsGroup initWithTitle:metaDataGroup:];
-[FI_TPreviewOptionsGroup defaultKeys];
-[FI_TPreviewOptionsGroup title];
-[FI_TPreviewOptionsGroup optionKeys];
-[FI_TPreviewOptionsGroup hasSpotlightAttributes];
-[FI_TPreviewOptionsGroup displayNameForKey:];
-[FI_TPreviewOptionsGroup hasCompositeKeys];

@end

@interface FI_TPreviewOptionsGroupSettings : NSObject {
    /* instance variables */
    {TNSRef<FI_TPreviewOptionsGroup, void>="fRef"@"FI_TPreviewOptionsGroup"} _group;
    {TNSRef<NSMutableSet<NSString *>, void>="fRef"@"NSMutableSet"} _activeKeys;
    {TNSWeakPtr<NSObject<TPreviewOptionsGroupSettingsDelegete>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
}

@property (T@"FI_TPreviewOptionsGroup",R,&,D,N) group;
@property (TB,R,D,N) allDisabled;
@property (TB,D,N) allEnabled;
@property (T@"NSSet",&,D,N) activeKeys;
@property (T@"NSObject<TPreviewOptionsGroupSettingsDelegete>",W,D,N) delegate;
@property (T@"NSArray",R,&,N) orderedActiveKeys;
@property (TB,R,D,N) isModifiedFromDefaults;

/* instance methods */
-[FI_TPreviewOptionsGroupSettings initWithGroup:];
-[FI_TPreviewOptionsGroupSettings delegate];
-[FI_TPreviewOptionsGroupSettings setDelegate:];
-[FI_TPreviewOptionsGroupSettings group];
-[FI_TPreviewOptionsGroupSettings activeKeys];
-[FI_TPreviewOptionsGroupSettings setActiveKeys:];
-[FI_TPreviewOptionsGroupSettings orderedActiveKeys];
-[FI_TPreviewOptionsGroupSettings isModifiedFromDefaults];
-[FI_TPreviewOptionsGroupSettings _setEnabled:forKey:];
-[FI_TPreviewOptionsGroupSettings setEnabled:forKey:];
-[FI_TPreviewOptionsGroupSettings keyIsEnabled:];
-[FI_TPreviewOptionsGroupSettings setAllEnabled:];
-[FI_TPreviewOptionsGroupSettings allEnabled];
-[FI_TPreviewOptionsGroupSettings allDisabled];

@end

@interface FI_TPreviewOptionsTagGroup : FI_TPreviewOptionsGroup

/* class methods */
+[FI_TPreviewOptionsTagGroup defaultGroup];

/* instance methods */
-[FI_TPreviewOptionsTagGroup initWithTitle:];
-[FI_TPreviewOptionsTagGroup hasSpotlightAttributes];
-[FI_TPreviewOptionsTagGroup displayNameForKey:];

@end

@interface FI_TProgressIndicator : NSProgressIndicator {
    /* instance variables */
    B _animateWhenIndeterminate;
}

@property (TB,N,V_animateWhenIndeterminate) animateWhenIndeterminate;

/* instance methods */
-[FI_TProgressIndicator initWithCoder:];
-[FI_TProgressIndicator initWithFrame:];
-[FI_TProgressIndicator initCommon];
-[FI_TProgressIndicator setAnimateWhenIndeterminate:];
-[FI_TProgressIndicator setIndeterminate:];
-[FI_TProgressIndicator viewDidMoveToWindow];
-[FI_TProgressIndicator animateWhenIndeterminate];

@end

@interface FI_TPromiseDragPasteboardReader : NSObject <NSPasteboardReading>

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TPromiseDragPasteboardReader readableTypesForPasteboard:];
+[FI_TPromiseDragPasteboardReader readingOptionsForType:pasteboard:];

/* instance methods */
-[FI_TPromiseDragPasteboardReader initWithPasteboardPropertyList:ofType:];

@end

@interface FI_TPromiseDragReceiver : NSObject <TCoalescingNodeObserverProtocol> {
    /* instance variables */
    {function<void (const TFENode &)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void (const TFENode &)>}} _promiseDragNodeAddedCallback;
    {function<void (const TFENodeVector &, const TError &)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void (const TFENodeVector &, const TError &)>}} _promiseDragCompletionCallback;
    {shared_ptr<TCoalescingNodeObserverCocoaBridge>="__ptr_"^{TCoalescingNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _nodeObserver;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _dropTargetNode;
    {vector<TString, std::__1::allocator<TString> >="__begin_"^{TString}"__end_"^{TString}"__end_cap_"{__compressed_pair<TString *, std::__1::allocator<TString> >="__value_"^{TString}}} _rawNamesOfPendingPromisedNodes;
    {shared_ptr<TPromiseDragReceiverThread>="__ptr_"^{TPromiseDragReceiverThread}"__cntrl_"^{__shared_weak_count}} _receiverThread;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TPromiseDragReceiver init];
-[FI_TPromiseDragReceiver initWithDropTargetNode:];
-[FI_TPromiseDragReceiver aboutToTearDown];
-[FI_TPromiseDragReceiver receivePromiseDrag:nodeAddedCallback:completionCallback:];
-[FI_TPromiseDragReceiver waitForPromisedNodesAsync];
-[FI_TPromiseDragReceiver coalescingNodeObserver:openSyncCompleted:];
-[FI_TPromiseDragReceiver coalescingNodeObserver:nodesAdded:toObservedNode:];
-[FI_TPromiseDragReceiver coalescingNodeObserver:nodesChanged:inObservedNode:];

@end

@interface FI_TPropertyColumnPreviewCreationDateController : FI_TPropertyColumnPreviewDateTextFieldController

/* instance methods */
-[FI_TPropertyColumnPreviewCreationDateController initCommon];

@end

@interface FI_TPropertyColumnPreviewCreationDateExtractor : FI_TPropertyCreationDateExtractor

/* instance methods */
-[FI_TPropertyColumnPreviewCreationDateExtractor init];

@end

@interface FI_TPropertyColumnPreviewDateTextFieldController : FI_TPropertyDateTextFieldController {
    /* instance variables */
    {TNSRef<NSString, void>="fRef"@"NSString"} _previewOptionKey;
    B _userDisabled;
}

@property (T@"NSString",R,&,D,N) previewOptionKey;
@property (TB,N,GisUserDisabled,V_userDisabled) userDisabled;

/* class methods */
+[FI_TPropertyColumnPreviewDateTextFieldController keyPathsForValuesAffectingShouldBeVisible];

/* instance methods */
-[FI_TPropertyColumnPreviewDateTextFieldController previewOptionKey];
-[FI_TPropertyColumnPreviewDateTextFieldController shouldFetchWhenDisabled];
-[FI_TPropertyColumnPreviewDateTextFieldController isApplicableToNodes:];
-[FI_TPropertyColumnPreviewDateTextFieldController shouldBeVisible];
-[FI_TPropertyColumnPreviewDateTextFieldController updateDisabledStateForKeys:];
-[FI_TPropertyColumnPreviewDateTextFieldController isUserDisabled];
-[FI_TPropertyColumnPreviewDateTextFieldController setUserDisabled:];

@end

@interface FI_TPropertyColumnPreviewKindAndSizeController : FI_TPropertyTextFieldController

/* instance methods */
-[FI_TPropertyColumnPreviewKindAndSizeController initCommon];

@end

@interface FI_TPropertyColumnPreviewKindWithoutArchitectureExtractor : FI_TPropertyKindWithoutArchitectureExtractor

/* instance methods */
-[FI_TPropertyColumnPreviewKindWithoutArchitectureExtractor init];
-[FI_TPropertyColumnPreviewKindWithoutArchitectureExtractor defaultValue];
-[FI_TPropertyColumnPreviewKindWithoutArchitectureExtractor prefetchValueOnSecondaryThread:cancelled:];
-[FI_TPropertyColumnPreviewKindWithoutArchitectureExtractor extractValueFromNodes:];
-[FI_TPropertyColumnPreviewKindWithoutArchitectureExtractor flush];

@end

@interface FI_TPropertyColumnPreviewLastOpenedDateController : FI_TPropertyColumnPreviewDateTextFieldController {
    /* instance variables */
    B _alwaysShow;
}

@property (TB,N,V_alwaysShow) alwaysShow;

/* instance methods */
-[FI_TPropertyColumnPreviewLastOpenedDateController initCommon];
-[FI_TPropertyColumnPreviewLastOpenedDateController shouldBeVisible];
-[FI_TPropertyColumnPreviewLastOpenedDateController shouldFetchWhenDisabled];
-[FI_TPropertyColumnPreviewLastOpenedDateController hasValue];
-[FI_TPropertyColumnPreviewLastOpenedDateController alwaysShow];
-[FI_TPropertyColumnPreviewLastOpenedDateController setAlwaysShow:];

@end

@interface FI_TPropertyColumnPreviewLastOpenedDateExtractor : FI_TPropertyLastOpenedDateExtractor

/* instance methods */
-[FI_TPropertyColumnPreviewLastOpenedDateExtractor init];

@end

@interface FI_TPropertyColumnPreviewModificationDateController : FI_TPropertyColumnPreviewDateTextFieldController

/* instance methods */
-[FI_TPropertyColumnPreviewModificationDateController initCommon];

@end

@interface FI_TPropertyColumnPreviewModificationDateExtractor : FI_TPropertyModificationDateExtractor

/* instance methods */
-[FI_TPropertyColumnPreviewModificationDateExtractor init];

@end

@interface FI_TPropertyColumnPreviewNameController : FI_TPropertyTitleBubbleViewController

@end

@interface FI_TPropertyColumnPreviewSizeExtractor : FI_TPropertyLogicalSizeExtractor

/* instance methods */
-[FI_TPropertyColumnPreviewSizeExtractor defaultValue];
-[FI_TPropertyColumnPreviewSizeExtractor prefetchValueOnSecondaryThread:cancelled:];
-[FI_TPropertyColumnPreviewSizeExtractor extractValueFromNodes:];
-[FI_TPropertyColumnPreviewSizeExtractor computeValue];

@end

@interface FI_TPropertyColumnPreviewSmallIconController : FI_TPropertyImageViewController <TPropertyThumbnailExtractorDelegate, TDraggingSource, TThumbnailExtractorDelegate> {
    /* instance variables */
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _nodes;
    {unordered_set<TFENode, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<TFENode> >="__table_"{__hash_table<TFENode, std::__1::hash<TFENode>, std::__1::equal_to<TFENode>, std::__1::allocator<TFENode> >="__bucket_list_"{unique_ptr<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *[], std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> > >="__ptr_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> **, std::__1::__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> > >="__value_"^^{__hash_node_base<std::__1::__hash_node<TFENode, void *> *>}"__value_"{__bucket_list_deallocator<std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> >="__data_"{__compressed_pair<unsigned long, std::__1::allocator<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *> *> >="__value_"Q}}}}"__p1_"{__compressed_pair<std::__1::__hash_node_base<std::__1::__hash_node<TFENode, void *> *>, std::__1::allocator<std::__1::__hash_node<TFENode, void *> > >="__value_"{__hash_node_base<std::__1::__hash_node<TFENode, void *> *>="__next_"^{__hash_node_base<std::__1::__hash_node<TFENode, void *> *>}}}"__p2_"{__compressed_pair<unsigned long, std::__1::hash<TFENode> >="__value_"Q}"__p3_"{__compressed_pair<float, std::__1::equal_to<TFENode> >="__value_"f}}} _pendingKeyNodes;
    {TNSWeakPtr<FI_TRunAfterHelper, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _pendingKeyNodesToken;
    B _wantsToWaitForThumbnails;
    {vector<TNotificationCenterObserver, std::__1::allocator<TNotificationCenterObserver> >="__begin_"^{TNotificationCenterObserver}"__end_"^{TNotificationCenterObserver}"__end_cap_"{__compressed_pair<TNotificationCenterObserver *, std::__1::allocator<TNotificationCenterObserver> >="__value_"^{TNotificationCenterObserver}}} _viewObservers;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _effectiveAppearanceObserver;
    {TNSWeakPtr<FI_TRunAfterHelper, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _updateAfterResizeToken;
    {TNSRef<NSObject, void>="fRef"@"NSObject"} _cachedValue;
    B _isApplicableToUI;
}

@property (TB,V_wantsToWaitForThumbnails) wantsToWaitForThumbnails;
@property (TB,N,GisApplicableToUI,V_isApplicableToUI) applicableToUI;
@property (T{vector<std::__1::pair<TFENode, TNSRef<NSImage, void> >, std::__1::allocator<std::__1::pair<TFENode, TNSRef<NSImage, void> > > >=^{pair<TFENode, TNSRef<NSImage, void> >}^{pair<TFENode, TNSRef<NSImage, void> >}{__compressed_pair<std::__1::pair<TFENode, TNSRef<NSImage, void> > *, std::__1::allocator<std::__1::pair<TFENode, TNSRef<NSImage, void> > > >=^{pair<TFENode, TNSRef<NSImage, void> >}}},R,N) nodeToImageList;
@property (T{TFENode=^{OpaqueNodeRef}},N) browserTargetNode;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TPropertyColumnPreviewSmallIconController keyPathsForValuesAffectingShouldBeVisible];

/* instance methods */
-[FI_TPropertyColumnPreviewSmallIconController initCommon];
-[FI_TPropertyColumnPreviewSmallIconController viewLoaded];
-[FI_TPropertyColumnPreviewSmallIconController aboutToTearDown];
-[FI_TPropertyColumnPreviewSmallIconController isApplicableToNodes:];
-[FI_TPropertyColumnPreviewSmallIconController shouldBeVisible];
-[FI_TPropertyColumnPreviewSmallIconController extractValueFromNodes:];
-[FI_TPropertyColumnPreviewSmallIconController updateIconSize];
-[FI_TPropertyColumnPreviewSmallIconController imageViewBackingPropertiesChanged];
-[FI_TPropertyColumnPreviewSmallIconController imageViewEffectiveAppearanceChanged];
-[FI_TPropertyColumnPreviewSmallIconController thumbnailValueExtractor];
-[FI_TPropertyColumnPreviewSmallIconController updateWithNodes:];
-[FI_TPropertyColumnPreviewSmallIconController flush];
-[FI_TPropertyColumnPreviewSmallIconController flushCachedValue];
-[FI_TPropertyColumnPreviewSmallIconController browserTargetNode];
-[FI_TPropertyColumnPreviewSmallIconController setBrowserTargetNode:];
-[FI_TPropertyColumnPreviewSmallIconController configureThumbnailer:iconSize:scaleFactor:];
-[FI_TPropertyColumnPreviewSmallIconController nodeToImageList];
-[FI_TPropertyColumnPreviewSmallIconController fetchIconifiedThumbnails];
-[FI_TPropertyColumnPreviewSmallIconController invalidateThumbnailForKeyNodes:];
-[FI_TPropertyColumnPreviewSmallIconController thumbnailTargetNodeForNode:];
-[FI_TPropertyColumnPreviewSmallIconController timesUpWaitingForThumbs];
-[FI_TPropertyColumnPreviewSmallIconController waitForThumbnail:];
-[FI_TPropertyColumnPreviewSmallIconController isAllowedToDragNodes:];
-[FI_TPropertyColumnPreviewSmallIconController startDragInView:withEvent:];
-[FI_TPropertyColumnPreviewSmallIconController draggingSession:endedAtPoint:operation:];
-[FI_TPropertyColumnPreviewSmallIconController beginDraggingNodes:mouseDownEvent:];
-[FI_TPropertyColumnPreviewSmallIconController draggingSession:sourceOperationMaskForDraggingContext:];
-[FI_TPropertyColumnPreviewSmallIconController dragFlockingImageComponentsForNode:];
-[FI_TPropertyColumnPreviewSmallIconController wantsToWaitForThumbnails];
-[FI_TPropertyColumnPreviewSmallIconController setWantsToWaitForThumbnails:];
-[FI_TPropertyColumnPreviewSmallIconController isApplicableToUI];
-[FI_TPropertyColumnPreviewSmallIconController setApplicableToUI:];

@end

@interface FI_TPropertyCreationDateController : FI_TPropertyDateTextFieldController

/* instance methods */
-[FI_TPropertyCreationDateController initCommon];

@end

@interface FI_TPropertyCreationDateExtractor : FI_IPropertyCreationDateExtractor

/* instance methods */
-[FI_TPropertyCreationDateExtractor isApplicableToNodes:];

@end

@interface FI_TPropertyDateTextFieldController : FI_TPropertyTextFieldController

@end

@interface FI_TPropertyICloudShareOwnerController : FI_TPropertyTextFieldController

/* instance methods */
-[FI_TPropertyICloudShareOwnerController initCommon];

@end

@interface FI_TPropertyICloudShareOwnerExtractor : FI_IPropertyTextExtractor

/* instance methods */
-[FI_TPropertyICloudShareOwnerExtractor extractValueFromNodes:];
-[FI_TPropertyICloudShareOwnerExtractor needsUpdateForProperty:];
-[FI_TPropertyICloudShareOwnerExtractor isApplicableToNodes:];

@end

@interface FI_TPropertyIconExtractor : FI_IPropertyImageExtractor {
    /* instance variables */
    d _iconSize;
    d _scaleFactor;
    B _darkBackground;
}

@property (Td,N,V_iconSize) iconSize;
@property (Td,N,V_scaleFactor) scaleFactor;
@property (TB,N,V_darkBackground) darkBackground;
@property (T{IconImageSpec=ddBB},R) imageSpec;

/* class methods */
+[FI_TPropertyIconExtractor keyPathsForValuesAffectingImageSpec];

/* instance methods */
-[FI_TPropertyIconExtractor init];
-[FI_TPropertyIconExtractor imageSpec];
-[FI_TPropertyIconExtractor extractValueFromNodes:];
-[FI_TPropertyIconExtractor needsUpdateForProperty:];
-[FI_TPropertyIconExtractor iconSize];
-[FI_TPropertyIconExtractor setIconSize:];
-[FI_TPropertyIconExtractor scaleFactor];
-[FI_TPropertyIconExtractor setScaleFactor:];
-[FI_TPropertyIconExtractor darkBackground];
-[FI_TPropertyIconExtractor setDarkBackground:];

@end

@interface FI_TPropertyImageViewController : FI_IPropertyValueController

@end

@interface FI_TPropertyKindExtractor : FI_IPropertyTextExtractor

/* instance methods */
-[FI_TPropertyKindExtractor extractValueFromNodes:];
-[FI_TPropertyKindExtractor needsUpdateForProperty:];

@end

@interface FI_TPropertyKindWithoutArchitectureExtractor : FI_TPropertyKindExtractor

/* instance methods */
-[FI_TPropertyKindWithoutArchitectureExtractor extractValueFromNodes:];
-[FI_TPropertyKindWithoutArchitectureExtractor needsUpdateForProperty:];

@end

@interface FI_TPropertyLastOpenedDateController : FI_TPropertyDateTextFieldController

/* instance methods */
-[FI_TPropertyLastOpenedDateController initCommon];

@end

@interface FI_TPropertyLastOpenedDateExtractor : FI_IPropertyLastOpenedDateExtractor

/* instance methods */
-[FI_TPropertyLastOpenedDateExtractor isApplicableToNodes:];

@end

@interface FI_TPropertyLogicalSizeExtractor : FI_TSizePropertyExtractor

/* class methods */
+[FI_TPropertyLogicalSizeExtractor extractor];

@end

@interface FI_TPropertyModificationDateController : FI_TPropertyDateTextFieldController

/* instance methods */
-[FI_TPropertyModificationDateController initCommon];

@end

@interface FI_TPropertyModificationDateExtractor : FI_IPropertyModificationDateExtractor

/* instance methods */
-[FI_TPropertyModificationDateExtractor isApplicableToNodes:];

@end

@interface FI_TPropertyNameController : FI_TPropertyTextFieldController

/* instance methods */
-[FI_TPropertyNameController initCommon];

@end

@interface FI_TPropertyNameExtractor : FI_IPropertyTextExtractor

/* instance methods */
-[FI_TPropertyNameExtractor extractValueFromNodes:];
-[FI_TPropertyNameExtractor needsUpdateForProperty:];

@end

@interface FI_TPropertyQLPreviewViewController : FI_IPropertyValueController <QLPreviewViewDelegate, FIAliasResolution> {
    /* instance variables */
    {TNSRef<FI_TQLMultiPreviewView, void>="fRef"@"FI_TQLMultiPreviewView"} _multiPreviewView;
    {shared_ptr<TQLPreviewViewQTEjectHelper>="__ptr_"^{TQLPreviewViewQTEjectHelper}"__cntrl_"^{__shared_weak_count}} _ejectHelper;
    {TNSRef<FI_TQLPreviewViewZoomController, void>="fRef"@"FI_TQLPreviewViewZoomController"} _zoomController;
    {TNSRef<FI_TQLMultiPreviewViewCommonDelegate, void>="fRef"@"FI_TQLMultiPreviewViewCommonDelegate"} _previewViewCommonDelegate;
    {shared_ptr<TDisableScreenUpdatesInWindow>="__ptr_"^{TDisableScreenUpdatesInWindow}"__cntrl_"^{__shared_weak_count}} _previewDrawingSynchronizer;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _timeMachineWillStartObserver;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _previewItemBinder;
}

@property (T{TFENode=^{OpaqueNodeRef}},N) browserTargetNode;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TPropertyQLPreviewViewController initCommon];
-[FI_TPropertyQLPreviewViewController dealloc];
-[FI_TPropertyQLPreviewViewController viewLoaded];
-[FI_TPropertyQLPreviewViewController aboutToTearDown];
-[FI_TPropertyQLPreviewViewController previewNodes];
-[FI_TPropertyQLPreviewViewController setView:];
-[FI_TPropertyQLPreviewViewController qlPreviewView];
-[FI_TPropertyQLPreviewViewController setValue:];
-[FI_TPropertyQLPreviewViewController browserTargetNode];
-[FI_TPropertyQLPreviewViewController setBrowserTargetNode:];
-[FI_TPropertyQLPreviewViewController handleBulkNodesChanged:observedNodes:];
-[FI_TPropertyQLPreviewViewController handleBulkNodesDeleted:observedNodes:];
-[FI_TPropertyQLPreviewViewController handleNodesGoingAway:];
-[FI_TPropertyQLPreviewViewController flush];
-[FI_TPropertyQLPreviewViewController updateWithNodes:];
-[FI_TPropertyQLPreviewViewController stopPlaying];
-[FI_TPropertyQLPreviewViewController refresh];
-[FI_TPropertyQLPreviewViewController isResizable];
-[FI_TPropertyQLPreviewViewController enablePreviewDrawingSynchronizer];
-[FI_TPropertyQLPreviewViewController cancelPreviewDrawingSynchronizer];
-[FI_TPropertyQLPreviewViewController previewView:customViewForPreviewItem:];
-[FI_TPropertyQLPreviewViewController previewView:willLoadPreviewItem:];
-[FI_TPropertyQLPreviewViewController previewView:didShowPreviewItem:];
-[FI_TPropertyQLPreviewViewController previewView:doubleClickedOnPreviewItem:];
-[FI_TPropertyQLPreviewViewController previewView:validateDrop:onPreviewItem:];
-[FI_TPropertyQLPreviewViewController previewView:acceptDrop:onPreviewItem:];
-[FI_TPropertyQLPreviewViewController previewView:pasteboardWriterForPreviewItem:];
-[FI_TPropertyQLPreviewViewController previewView:draggingItemsForPreviewItem:];
-[FI_TPropertyQLPreviewViewController alias:resolvedAs:temporaryNode:];

@end

@interface FI_TPropertyQLPreviewViewExtractor : FI_IPropertyValueExtractor {
    /* instance variables */
    {vector<TString, std::__1::allocator<TString> >="__begin_"^{TString}"__end_"^{TString}"__end_cap_"{__compressed_pair<TString *, std::__1::allocator<TString> >="__value_"^{TString}}} _nodeSuffixes;
}

/* instance methods */
-[FI_TPropertyQLPreviewViewExtractor isApplicableToNodes:];
-[FI_TPropertyQLPreviewViewExtractor extractValueFromNodes:];
-[FI_TPropertyQLPreviewViewExtractor needsUpdateForProperty:nodes:];
-[FI_TPropertyQLPreviewViewExtractor flush];

@end

@interface FI_TPropertyShortVersionController : FI_TPropertyTextFieldController

/* instance methods */
-[FI_TPropertyShortVersionController initCommon];

@end

@interface FI_TPropertyShortVersionExtractor : FI_IPropertyTextExtractor

/* instance methods */
-[FI_TPropertyShortVersionExtractor extractValueFromNodes:];
-[FI_TPropertyShortVersionExtractor needsUpdateForProperty:];
-[FI_TPropertyShortVersionExtractor isApplicableToNodes:];

@end

@interface FI_TPropertyTagInfoApplicator : FI_IPropertyArrayApplicator

/* instance methods */
-[FI_TPropertyTagInfoApplicator applyValue:toNodes:];
-[FI_TPropertyTagInfoApplicator canModifyNodes:];

@end

@interface FI_TPropertyTagInfoExtractor : FI_IPropertyArrayExtractor

/* instance methods */
-[FI_TPropertyTagInfoExtractor init];
-[FI_TPropertyTagInfoExtractor prefetchValueOnSecondaryThread:cancelled:];
-[FI_TPropertyTagInfoExtractor extractValueFromNodes:];
-[FI_TPropertyTagInfoExtractor needsUpdateForProperty:];
-[FI_TPropertyTagInfoExtractor isApplicableToNodes:];
-[FI_TPropertyTagInfoExtractor flush];

@end

@interface FI_TPropertyTaggingTokenFieldController : FI_IPropertyScrollViewController {
    /* instance variables */
    {TNSRef<NSArray<FI_TTagInfo *>, void>="fRef"@"NSArray"} _origTagInfos;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _tokenFieldDidEndEditingObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _forceTokenFieldToCommitObserver;
    {TNSRef<NSArray<NSLayoutConstraint *>, void>="fRef"@"NSArray"} _minAndMaxHeightConstraints;
}

/* instance methods */
-[FI_TPropertyTaggingTokenFieldController initCommon];
-[FI_TPropertyTaggingTokenFieldController viewLoaded];
-[FI_TPropertyTaggingTokenFieldController aboutToTearDown];
-[FI_TPropertyTaggingTokenFieldController setShowSuggestionsTableInMenu:];
-[FI_TPropertyTaggingTokenFieldController configureMinRowCount:maxRowCount:];
-[FI_TPropertyTaggingTokenFieldController setSubview:];
-[FI_TPropertyTaggingTokenFieldController updateWithNodes:];
-[FI_TPropertyTaggingTokenFieldController flush];
-[FI_TPropertyTaggingTokenFieldController applyValueToNodes:];
-[FI_TPropertyTaggingTokenFieldController nodesWillChange];
-[FI_TPropertyTaggingTokenFieldController textDidEndEditing:];

@end

@interface FI_TPropertyTextFieldController : FI_IPropertyValueController

/* class methods */
+[FI_TPropertyTextFieldController keyPathsForValuesAffectingShouldBeVisible];

/* instance methods */
-[FI_TPropertyTextFieldController shouldBeVisible];

@end

@interface FI_TPropertyThumbnailExtractor : FI_TPropertyIconExtractor {
    /* instance variables */
    {shared_ptr<TThumbnailExtractorController>="__ptr_"^{TThumbnailExtractorController}"__cntrl_"^{__shared_weak_count}} _thumbnailController;
    {TNSWeakPtr<NSObject<TPropertyThumbnailExtractorDelegate>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _thumbnailTargetNode;
    {vector<double, std::__1::allocator<double> >="__begin_"^d"__end_"^d"__end_cap_"{__compressed_pair<double *, std::__1::allocator<double> >="__value_"^d}} _randomAnglesForStack;
    {vector<std::__1::pair<TFENode, TNSRef<NSImage, void> >, std::__1::allocator<std::__1::pair<TFENode, TNSRef<NSImage, void> > > >="__begin_"^{pair<TFENode, TNSRef<NSImage, void> >}"__end_"^{pair<TFENode, TNSRef<NSImage, void> >}"__end_cap_"{__compressed_pair<std::__1::pair<TFENode, TNSRef<NSImage, void> > *, std::__1::allocator<std::__1::pair<TFENode, TNSRef<NSImage, void> > > >="__value_"^{pair<TFENode, TNSRef<NSImage, void> >}}} _nodeToImageList;
}

@property (T{shared_ptr<TThumbnailExtractorController>=^{TThumbnailExtractorController}^{__shared_weak_count}},D,N) thumbnailController;
@property (T@"NSObject<TPropertyThumbnailExtractorDelegate>",W,D,N) delegate;
@property (T{TFENode=^{OpaqueNodeRef}},N,V_thumbnailTargetNode) thumbnailTargetNode;
@property (T{vector<double, std::__1::allocator<double> >=^d^d{__compressed_pair<double *, std::__1::allocator<double> >=^d}},R,N,V_randomAnglesForStack) randomAnglesForStack;
@property (T{vector<std::__1::pair<TFENode, TNSRef<NSImage, void> >, std::__1::allocator<std::__1::pair<TFENode, TNSRef<NSImage, void> > > >=^{pair<TFENode, TNSRef<NSImage, void> >}^{pair<TFENode, TNSRef<NSImage, void> >}{__compressed_pair<std::__1::pair<TFENode, TNSRef<NSImage, void> > *, std::__1::allocator<std::__1::pair<TFENode, TNSRef<NSImage, void> > > >=^{pair<TFENode, TNSRef<NSImage, void> >}}},R,N) nodeToImageList;

/* instance methods */
-[FI_TPropertyThumbnailExtractor init];
-[FI_TPropertyThumbnailExtractor delegate];
-[FI_TPropertyThumbnailExtractor setDelegate:];
-[FI_TPropertyThumbnailExtractor thumbnailController];
-[FI_TPropertyThumbnailExtractor setThumbnailController:];
-[FI_TPropertyThumbnailExtractor setIconSize:];
-[FI_TPropertyThumbnailExtractor extractValueFromNodes:];
-[FI_TPropertyThumbnailExtractor extractValueFromNodes:partialOk:];
-[FI_TPropertyThumbnailExtractor updateImageAngles::];
-[FI_TPropertyThumbnailExtractor nodeToImageList];
-[FI_TPropertyThumbnailExtractor thumbnailTargetNode];
-[FI_TPropertyThumbnailExtractor setThumbnailTargetNode:];
-[FI_TPropertyThumbnailExtractor randomAnglesForStack];

@end

@interface FI_TPropertyTitleBubbleViewController : FI_IPropertyValueController {
    /* instance variables */
    {TNSRef<NSDictionary, void>="fRef"@"NSDictionary"} _titleAttributes;
    q _textAlignment;
    {TICloudStateCoordinator="fBRBadgePrevious"i"fBRBadgeCurrent"i"fProgressStatus"{TNodeProgressStatus="fIcon"{TIconRef="fIconRef"{TRef<OpaqueIconRef *, TRetainReleasePolicy<IconRef> >="fRef"^{OpaqueIconRef}}}"fOperationState"I"fPercentageDone"f"fOperationType"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fCancellable"B"fCancelled"B"fPausable"B"fUserDownload"B"fImage"{TNSRef<NSImage, void>="fRef"@"NSImage"}"fDownloadPercentageDone"f"fDownloadTotalSize"q"fDownloadCompletedSize"q"fUploadPercentageDone"f"fUploadTotalSize"q"fUploadCompletedSize"q}"incrementalProgress"d} _iCloudStateCoordinator;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _iCloudDownloadHandler;
    {TNSRef<FI_TInlineProgressView, void>="fRef"@"FI_TInlineProgressView"} _progressView;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _screenTimeBadge;
    {TNSRef<FI_TICloudBadgePlaceholderView, void>="fRef"@"FI_TICloudBadgePlaceholderView"} _iCloudPlaceHolderView;
}

@property (T@"FI_TDesktopTitleBubbleView",R,&,N) titleView;
@property (Tq,N,V_textAlignment) textAlignment;

/* class methods */
+[FI_TPropertyTitleBubbleViewController keyPathsForValuesAffectingShouldBeVisible];

/* instance methods */
-[FI_TPropertyTitleBubbleViewController initCommon];
-[FI_TPropertyTitleBubbleViewController needsUpdateForProperty:];
-[FI_TPropertyTitleBubbleViewController viewLoaded];
-[FI_TPropertyTitleBubbleViewController titleView];
-[FI_TPropertyTitleBubbleViewController setTextAlignment:];
-[FI_TPropertyTitleBubbleViewController titleAttributes];
-[FI_TPropertyTitleBubbleViewController setValue:];
-[FI_TPropertyTitleBubbleViewController shouldShowPlaceHolder];
-[FI_TPropertyTitleBubbleViewController updateWithNodes:];
-[FI_TPropertyTitleBubbleViewController font];
-[FI_TPropertyTitleBubbleViewController shouldBeVisible];
-[FI_TPropertyTitleBubbleViewController handleBulkNodesChanged:observedNodes:];
-[FI_TPropertyTitleBubbleViewController setICloudBadge:node:toolTip:clickHandler:];
-[FI_TPropertyTitleBubbleViewController updateICloudBadgeForNode:];
-[FI_TPropertyTitleBubbleViewController updateScreenTimeBadgeForNode:];
-[FI_TPropertyTitleBubbleViewController hasProgressView];
-[FI_TPropertyTitleBubbleViewController progressView];
-[FI_TPropertyTitleBubbleViewController updateProgressView];
-[FI_TPropertyTitleBubbleViewController textAlignment];

@end

@interface FI_TQLMultiPreviewItem : NSObject <QLPreviewItem, QLPreviewItemPrivate> {
    /* instance variables */
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _nodes;
}

@property (Tr^{TFENodeVector=^{TFENode}^{TFENode}{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >=^{TFENode}}},R,D,N) nodes;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;
@property (T@"NSURL",R) previewItemURL;
@property (T@"NSString",R) previewItemTitle;
@property (T@,R) previewItemDisplayState;
@property (T@"NSURL",R) launchURL;
@property (T@"NSString",R) previewItemContentType;
@property (T@"NSString",R) previewItemLocalizedDescription;
@property (T@"NSString",R) previewItemDisplayName;
@property (T@"NSString",R) searchableItemUniqueIdentifier;
@property (T@"NSString",R) applicationBundleIdentifier;
@property (T@"NSString",R,C) extensionPath;
@property (T@"NSString",R,C) queryString;
@property (T@"NSString",R) searchableItemTitle;
@property (T@"NSURL",R) searchableItemURL;

/* instance methods */
-[FI_TQLMultiPreviewItem initWithNodes:];
-[FI_TQLMultiPreviewItem isEqual:];
-[FI_TQLMultiPreviewItem nodes];
-[FI_TQLMultiPreviewItem urlString];
-[FI_TQLMultiPreviewItem previewItemURL];
-[FI_TQLMultiPreviewItem previewItemTitle];
-[FI_TQLMultiPreviewItem launchURL];
-[FI_TQLMultiPreviewItem previewItemLocalizedDescription];
-[FI_TQLMultiPreviewItem previewItemDisplayName];
-[FI_TQLMultiPreviewItem createImageForMaximumSize:options:];

@end

@interface FI_TQLMultiPreviewView : FI_TUpdateLayerView <QLPreviewCustomView, TMarkTornDown> {
    /* instance variables */
    @"FI_TQLMultiPreviewViewImageStackController" _imageStackController;
    B _imageStackControllerNeedsRelease;
    {TNSRef<FI_TQLMultiPreviewItem, void>="fRef"@"FI_TQLMultiPreviewItem"} _previewItem;
    B _isTornDown;
}

@property (T@"FI_TQLMultiPreviewViewImageStackController",R,&,D) iconController;
@property (T@"<QLPreviewItem>",&,D) previewItem;
@property (TB,GisTornDown,V_isTornDown) tornDown;
@property (T{vector<std::__1::pair<TFENode, TNSRef<NSImage, void> >, std::__1::allocator<std::__1::pair<TFENode, TNSRef<NSImage, void> > > >=^{pair<TFENode, TNSRef<NSImage, void> >}^{pair<TFENode, TNSRef<NSImage, void> >}{__compressed_pair<std::__1::pair<TFENode, TNSRef<NSImage, void> > *, std::__1::allocator<std::__1::pair<TFENode, TNSRef<NSImage, void> > > >=^{pair<TFENode, TNSRef<NSImage, void> >}}},R,N) nodeToImageList;
@property (Tc,R) isLoaded;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TQLMultiPreviewView qlMultiPreviewView:];
+[FI_TQLMultiPreviewView keyPathsForValuesAffectingIsLoaded];

/* instance methods */
-[FI_TQLMultiPreviewView initWithFrame:];
-[FI_TQLMultiPreviewView dealloc];
-[FI_TQLMultiPreviewView configureThumbnailer:iconSize:scaleFactor:];
-[FI_TQLMultiPreviewView aboutToTearDown];
-[FI_TQLMultiPreviewView iconController];
-[FI_TQLMultiPreviewView nodeToImageList];
-[FI_TQLMultiPreviewView previewItem];
-[FI_TQLMultiPreviewView setPreviewItem:];
-[FI_TQLMultiPreviewView flushCachedMultiIcon];
-[FI_TQLMultiPreviewView isLoaded];
-[FI_TQLMultiPreviewView close];
-[FI_TQLMultiPreviewView isTornDown];
-[FI_TQLMultiPreviewView setTornDown:];

@end

@interface FI_TQLMultiPreviewViewCommonDelegate : NSObject <QLPreviewViewDelegate> {
    /* instance variables */
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _browserTargetNode;
}

@property (T{TFENode=^{OpaqueNodeRef}},V_browserTargetNode) browserTargetNode;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TQLMultiPreviewViewCommonDelegate isAllowedToDragNodes:];
-[FI_TQLMultiPreviewViewCommonDelegate findMultiPreviewViewInPreviewView:];
-[FI_TQLMultiPreviewViewCommonDelegate newPasteboardWriterForNode:inPreviewView:];
-[FI_TQLMultiPreviewViewCommonDelegate createMultiPreviewView:forPreviewItem:];
-[FI_TQLMultiPreviewViewCommonDelegate previewView:validateDrop:onPreviewItem:];
-[FI_TQLMultiPreviewViewCommonDelegate previewView:acceptDrop:onPreviewItem:];
-[FI_TQLMultiPreviewViewCommonDelegate previewView:pasteboardWriterForPreviewItem:];
-[FI_TQLMultiPreviewViewCommonDelegate previewView:draggingItemsForPreviewItem:];
-[FI_TQLMultiPreviewViewCommonDelegate browserTargetNode];
-[FI_TQLMultiPreviewViewCommonDelegate setBrowserTargetNode:];

@end

@interface FI_TQLMultiPreviewViewImageStackController : FI_TPropertyColumnPreviewSmallIconController

/* instance methods */
-[FI_TQLMultiPreviewViewImageStackController isApplicableToNodes:];
-[FI_TQLMultiPreviewViewImageStackController flush];
-[FI_TQLMultiPreviewViewImageStackController fetchIconifiedThumbnails];

@end

@interface FI_TQLPreviewViewWrapper : FI_TUpdateLayerView {
    /* instance variables */
    {TNSRef<QLPreviewView, void>="fRef"@"QLPreviewView"} _qlPreviewView;
}

@property (T@"QLPreviewView",R,&,D) qlPreviewView;
@property (T@"<QLPreviewViewDelegate>",D) delegate;

/* class methods */
+[FI_TQLPreviewViewWrapper keyPathsForValuesAffectingDelegate];

/* instance methods */
-[FI_TQLPreviewViewWrapper initCommon];
-[FI_TQLPreviewViewWrapper qlPreviewView];
-[FI_TQLPreviewViewWrapper delegate];
-[FI_TQLPreviewViewWrapper setDelegate:];

@end

@interface FI_TQLPreviewViewZoomController : NSObject <ISpawnOriginDelegateProtocol, TQLPreviewWindowControllerProtocol, QLSeamlessCloserDelegate> {
    /* instance variables */
    @"QLPreviewView" _qlPreviewView;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TQLPreviewViewZoomController initWithPreviewView:];
-[FI_TQLPreviewViewZoomController dealloc];
-[FI_TQLPreviewViewZoomController globalZoomRectForNode:];
-[FI_TQLPreviewViewZoomController zoomImageForNode:contentRect:];
-[FI_TQLPreviewViewZoomController window];
-[FI_TQLPreviewViewZoomController quickLookSharedPreviewView];
-[FI_TQLPreviewViewZoomController seamlessCloserSourceFrameOnScreenForPreviewItem:];
-[FI_TQLPreviewViewZoomController seamlessCloserTransitionImageForPreviewItem:contentRect:];
-[FI_TQLPreviewViewZoomController seamlessCloserSourcePreviewViewForPreviewItem:];
-[FI_TQLPreviewViewZoomController quickLookHandleEvent:];
-[FI_TQLPreviewViewZoomController isBackupBrowser];

@end

@interface FI_TQLPreviewWindowController : NSObject <QLPreviewPanelDataSource, QLPreviewPanelDelegate, FIAliasResolution, TCoalescingNodeObserverProtocol> {
    /* instance variables */
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _nodes;
    {TNSWeakPtr<NSObject<TQLPreviewWindowControllerProtocol>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakActiveViewController;
    I _avcRespondsToFlags;
    {TNSRef<QLPreviewPanel, void>="fRef"@"QLPreviewPanel"} _previewPanel;
    {shared_ptr<TCoalescingNodeObserverCocoaBridge>="__ptr_"^{TCoalescingNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _nodeObserver;
    {shared_ptr<TQLPreviewWindowQTEjectHelper>="__ptr_"^{TQLPreviewWindowQTEjectHelper}"__cntrl_"^{__shared_weak_count}} _ejectHelper;
    B _canZoom;
    B _positionNearPreviewItem;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _overrideNode;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _dateTimeFormattersChangedObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _previewPanelWillClosedObserver;
    {TNSWeakPtr<FI_TRunAfterHelper, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _tearDownToken;
}

@property (T@"NSObject<TQLPreviewWindowControllerProtocol>",W,D,N) activeViewController;
@property (TB,N,V_positionNearPreviewItem) positionNearPreviewItem;
@property (T{TFENode=^{OpaqueNodeRef}},N,V_overrideNode) overrideNode;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TQLPreviewWindowController controller];
+[FI_TQLPreviewWindowController panelExists];
+[FI_TQLPreviewWindowController panelIsShowing];
+[FI_TQLPreviewWindowController isActiveViewController:];
+[FI_TQLPreviewWindowController quickLookShouldOpenFullscreenWithEvent:];
+[FI_TQLPreviewWindowController quickLookMenuItemTitleForNodes:actualCount:fullScreen:];

/* instance methods */
-[FI_TQLPreviewWindowController init];
-[FI_TQLPreviewWindowController dealloc];
-[FI_TQLPreviewWindowController updatePanelConfigurationForBackupBrowser:];
-[FI_TQLPreviewWindowController showFullScreen:];
-[FI_TQLPreviewWindowController beginPreviewPanelControl:];
-[FI_TQLPreviewWindowController endPreviewPanelControl:];
-[FI_TQLPreviewWindowController hide];
-[FI_TQLPreviewWindowController activeViewController];
-[FI_TQLPreviewWindowController setActiveViewController:];
-[FI_TQLPreviewWindowController setCanZoom:];
-[FI_TQLPreviewWindowController nodes];
-[FI_TQLPreviewWindowController setNodes:];
-[FI_TQLPreviewWindowController previewAtIndex:];
-[FI_TQLPreviewWindowController removeNodes:];
-[FI_TQLPreviewWindowController coalescingNodeObserver:nodesChanged:inObservedNode:];
-[FI_TQLPreviewWindowController coalescingNodeObserver:nodesDeleted:fromObservedNode:];
-[FI_TQLPreviewWindowController coalescingNodeObserver:nodesGoingAway:];
-[FI_TQLPreviewWindowController updatePreviewPanel];
-[FI_TQLPreviewWindowController reloadData];
-[FI_TQLPreviewWindowController refreshCurrentPreviewNode];
-[FI_TQLPreviewWindowController updateDisplayedDates];
-[FI_TQLPreviewWindowController numberOfPreviewItemsInPreviewPanel:];
-[FI_TQLPreviewWindowController previewPanel:previewItemAtIndex:];
-[FI_TQLPreviewWindowController alias:resolvedAs:temporaryNode:];
-[FI_TQLPreviewWindowController previewPanel:sourceFrameOnScreenForPreviewItem:];
-[FI_TQLPreviewWindowController previewPanel:shouldShowShareButtonForItem:];
-[FI_TQLPreviewWindowController previewPanel:transitionImageForPreviewItem:contentRect:];
-[FI_TQLPreviewWindowController previewPanel:shouldOpenURL:forPreviewItem:];
-[FI_TQLPreviewWindowController previewPanel:shouldShowOpenButtonForItem:];
-[FI_TQLPreviewWindowController previewPanel:sharedPreviewViewForPreviewItem:];
-[FI_TQLPreviewWindowController previewPanel:handleEvent:];
-[FI_TQLPreviewWindowController previewPanelWillClose:];
-[FI_TQLPreviewWindowController positionNearPreviewItem];
-[FI_TQLPreviewWindowController setPositionNearPreviewItem:];
-[FI_TQLPreviewWindowController overrideNode];
-[FI_TQLPreviewWindowController setOverrideNode:];

@end

@interface FI_TRenameOperation : FI_TFileSystemOperation

/* instance methods */
-[FI_TRenameOperation makeDelegate];
-[FI_TRenameOperation configureOperationRecord:forNode:];
-[FI_TRenameOperation setUpOperationRecordForIndex:withName:andExtensionState:];
-[FI_TRenameOperation authorizationPrompt];

@end

@interface FI_TRenameOperationDelegate : FI_TFileSystemOperationDelegate {
    /* instance variables */
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _newName;
    {TriStateBool="fState"i} _extensionHiddenState;
    {TriStateBool="fState"i} _changeExtensionResponse;
    B _isBulkRename;
}

/* class methods */
+[FI_TRenameOperationDelegate validateNewName:forNode:isDisplayName:allowInteraction:];
+[FI_TRenameOperationDelegate isReservedName:syntaxHint:];

/* instance methods */
-[FI_TRenameOperationDelegate newName];
-[FI_TRenameOperationDelegate extensionHiddenState];
-[FI_TRenameOperationDelegate setIsBulkRename:];
-[FI_TRenameOperationDelegate asyncNodeOperation:errorNotification:error:reply:];
-[FI_TRenameOperationDelegate asyncNodeOperation:subOperationCompleted:targetNode:];
-[FI_TRenameOperationDelegate configureNewName:forNode:isDisplayName:allowInteraction:];

@end

@interface FI_TRenameUndoRedoOperationDelegate : FI_TRenameOperationDelegate {
    /* instance variables */
    {unique_ptr<TRenameUndoRedoOperationHelper, std::__1::default_delete<TRenameUndoRedoOperationHelper> >="__ptr_"{__compressed_pair<TRenameUndoRedoOperationHelper *, std::__1::default_delete<TRenameUndoRedoOperationHelper> >="__value_"^{TRenameUndoRedoOperationHelper}}} _actionHelper;
    B _needToReselectNode;
    i _renameOpCount;
    B _isUndo;
    {TriStateBool="fState"i} _pendingIsUndo;
}

/* class methods */
+[FI_TRenameUndoRedoOperationDelegate makeDelegateWithRenameAction:];

/* instance methods */
-[FI_TRenameUndoRedoOperationDelegate setIsUndo:];
-[FI_TRenameUndoRedoOperationDelegate setNeedToReselectNode:];
-[FI_TRenameUndoRedoOperationDelegate asyncNodeOperation:subOperationStarted:];
-[FI_TRenameUndoRedoOperationDelegate asyncNodeOperation:subOperationCompleted:targetNode:];
-[FI_TRenameUndoRedoOperationDelegate configureNewName:forNode:isDisplayName:allowInteraction:];

@end

@interface FI_TRoundedContentView : FI_TUpdateLayerView

/* instance methods */
-[FI_TRoundedContentView initCommon];

@end

@interface FI_TRunAfterHelper : NSObject <TMarkTornDown> {
    /* instance variables */
    {unique_function<void ()>="fLambdaHolder"{unique_ptr<fstd::finder_callable_details::callable_holder_base<void>, std::__1::default_delete<fstd::finder_callable_details::callable_holder_base<void> > >="__ptr_"{__compressed_pair<fstd::finder_callable_details::callable_holder_base<void> *, std::__1::default_delete<fstd::finder_callable_details::callable_holder_base<void> > >="__value_"^{callable_holder_base<void>}}}} _functor;
    B _onMainThread;
    {TNSRef<FI_TRunAfterHelper, void>="fRef"@"FI_TRunAfterHelper"} _strongSelf;
    {TSpinLock="fSpinLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}} _strongSelfRunAfterLock;
    B _cancelled;
}

@property (TB,D,GisTornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TRunAfterHelper postFunctor:delayInSec:onMainThread:];

/* instance methods */
-[FI_TRunAfterHelper initWithFunctor:onMainThread:];
-[FI_TRunAfterHelper isTornDown];
-[FI_TRunAfterHelper setTornDown:];
-[FI_TRunAfterHelper post];
-[FI_TRunAfterHelper cancel];

@end

@interface FI_TRunSoonHelper : NSObject {
    /* instance variables */
    Q _validatorID;
    {unique_function<void ()>="fLambdaHolder"{unique_ptr<fstd::finder_callable_details::callable_holder_base<void>, std::__1::default_delete<fstd::finder_callable_details::callable_holder_base<void> > >="__ptr_"{__compressed_pair<fstd::finder_callable_details::callable_holder_base<void> *, std::__1::default_delete<fstd::finder_callable_details::callable_holder_base<void> > >="__value_"^{callable_holder_base<void>}}}} _functor;
    i _dispatchType;
}

/* class methods */
+[FI_TRunSoonHelper postFunctor:withValidatorID:andDispatchType:];

/* instance methods */
-[FI_TRunSoonHelper initWithFunctor:withValidatorID:andDispatchType:];
-[FI_TRunSoonHelper repost];
-[FI_TRunSoonHelper post];
-[FI_TRunSoonHelper dispatch];

@end

@interface FI_TSTFTextField : FI_TTextField {
    /* instance variables */
    B _becomingFirstResponder;
    {function<bool (FI_TSTFTextField *)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<bool (FI_TSTFTextField *)>}} _startEditingCallback;
}

/* instance methods */
-[FI_TSTFTextField acceptsFirstResponder];
-[FI_TSTFTextField becomeFirstResponder];
-[FI_TSTFTextField startEditingCallback];
-[FI_TSTFTextField assignStartEditingCallback:];

@end

@interface FI_TScopeBarRadioButtonCell : FI_TButtonCell

/* instance methods */
-[FI_TScopeBarRadioButtonCell accessibilityAttributeValue:];

@end

@interface FI_TScopeBarRadioGroupView : FI_TUpdateLayerView

/* instance methods */
-[FI_TScopeBarRadioGroupView accessibilityIsIgnored];
-[FI_TScopeBarRadioGroupView accessibilityIsAttributeSettable:];
-[FI_TScopeBarRadioGroupView accessibilityAttributeNames];
-[FI_TScopeBarRadioGroupView accessibilityAttributeValue:];
-[FI_TScopeBarRadioGroupView firstBaselineOffsetFromTop];
-[FI_TScopeBarRadioGroupView lastBaselineOffsetFromBottom];

@end

@interface FI_TScopeBarStackView : NSStackView {
    /* instance variables */
    @"NSView" _viewToSwapIn;
    @"NSView" _viewToSwapOut;
}

@property (T@"NSView",&,V_viewToSwapIn) viewToSwapIn;
@property (T@"NSView",&,V_viewToSwapOut) viewToSwapOut;

/* instance methods */
-[FI_TScopeBarStackView layout];
-[FI_TScopeBarStackView viewToSwapIn];
-[FI_TScopeBarStackView setViewToSwapIn:];
-[FI_TScopeBarStackView viewToSwapOut];
-[FI_TScopeBarStackView setViewToSwapOut:];

@end

@interface FI_TScreen : NSObject

/* class methods */
+[FI_TScreen primaryScreen];
+[FI_TScreen primaryScreenFrame];
+[FI_TScreen primaryScreenVisibleFrame];
+[FI_TScreen primaryScreenDisplayID];
+[FI_TScreen cgScaleFactorForScreen:];
+[FI_TScreen primaryScreenCGScaleFactor];
+[FI_TScreen cgScaleFactorForGreatestAreaScreenRect:];
+[FI_TScreen availableScaleFactors];
+[FI_TScreen greatestAreaScreenForRect:];
+[FI_TScreen greatestAreaScreenForPoint:];
+[FI_TScreen closestScreenForOffScreenRect:];
+[FI_TScreen closestScreenForOffScreenPoint:];
+[FI_TScreen availableWindowPositioningBoundsForRect:];
+[FI_TScreen availableWindowPositioningBoundsForPoint:];
+[FI_TScreen screenWithDisplayID:];
+[FI_TScreen forceWindowOntoPrimaryDisplay:offsetFromBottom:];
+[FI_TScreen backupWindowMaximumSize];
+[FI_TScreen minimumBackupDistanceFromMonitorEdge];

@end

@interface FI_TScriptableWindowController : NSWindowController <TMarkTornDown> {
    /* instance variables */
    B tornDown;
}

@property (TB,GisTornDown,VtornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TScriptableWindowController aboutToTearDown];
-[FI_TScriptableWindowController windowDidEndLiveResize:];
-[FI_TScriptableWindowController windowWillClose:];
-[FI_TScriptableWindowController windowDidEndMove:];
-[FI_TScriptableWindowController isTornDown];
-[FI_TScriptableWindowController setTornDown:];

@end

@interface FI_TScrollView : NSScrollView

/* instance methods */
-[FI_TScrollView initWithFrame:];
-[FI_TScrollView initWithCoder:];
-[FI_TScrollView initCommon];
-[FI_TScrollView setControlSize:];
-[FI_TScrollView controlSize];
-[FI_TScrollView viewWillMoveToWindow:];
-[FI_TScrollView viewDidMoveToWindow];
-[FI_TScrollView viewWillMoveToSuperview:];
-[FI_TScrollView viewDidMoveToSuperview];

@end

@interface FI_TSearchCriteriaSheetController : NSWindowController <TMarkTornDown> {
    /* instance variables */
    @"FI_TTableViewController" _tableViewController;
    @"FI_TTableViewDataSource" _tableViewDataSource;
    {TNSWeakPtr<NSObject<TSearchCriteriaSheetDelegate>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
    {TNSRef<NSWindow, void>="fRef"@"NSWindow"} _parentWindow;
    {TNSRef<NSArray, void>="fRef"@"NSArray"} _attributeNamesInMenu;
    B _isBackupBrowserWindow;
    B tornDown;
}

@property (T@"NSObject<TSearchCriteriaSheetDelegate>",W,D) delegate;
@property (TB,GisTornDown,VtornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TSearchCriteriaSheetController initWithParentWindow:attributeNamesInMenu:isBackupBrowserWindow:];
-[FI_TSearchCriteriaSheetController aboutToTearDown];
-[FI_TSearchCriteriaSheetController delegate];
-[FI_TSearchCriteriaSheetController setDelegate:];
-[FI_TSearchCriteriaSheetController windowDidLoad];
-[FI_TSearchCriteriaSheetController showSheet:];
-[FI_TSearchCriteriaSheetController showWindow:];
-[FI_TSearchCriteriaSheetController close];
-[FI_TSearchCriteriaSheetController okButtonPressed:];
-[FI_TSearchCriteriaSheetController cancelButtonPressed:];
-[FI_TSearchCriteriaSheetController sheetDidEnd:returnCode:contextInfo:];
-[FI_TSearchCriteriaSheetController isTornDown];
-[FI_TSearchCriteriaSheetController setTornDown:];

@end

@interface FI_TSearchCriteriaTableViewItem : FI_TTableViewItem {
    /* instance variables */
    @"NSString" _attributeName;
    @"NSString" _localizedAttributeName;
    @"NSString" _localizedAttributeDescription;
    Q _dataType;
    B _inMenu;
}

@property (T@"NSString",C,V_attributeName) attributeName;
@property (T@"NSString",C,V_localizedAttributeName) localizedAttributeName;
@property (T@"NSString",C,V_localizedAttributeDescription) localizedAttributeDescription;
@property (TQ,V_dataType) dataType;
@property (TB,V_inMenu) inMenu;

/* instance methods */
-[FI_TSearchCriteriaTableViewItem initWithAttributeName:];
-[FI_TSearchCriteriaTableViewItem dealloc];
-[FI_TSearchCriteriaTableViewItem attributeName];
-[FI_TSearchCriteriaTableViewItem setAttributeName:];
-[FI_TSearchCriteriaTableViewItem localizedAttributeName];
-[FI_TSearchCriteriaTableViewItem setLocalizedAttributeName:];
-[FI_TSearchCriteriaTableViewItem localizedAttributeDescription];
-[FI_TSearchCriteriaTableViewItem setLocalizedAttributeDescription:];
-[FI_TSearchCriteriaTableViewItem dataType];
-[FI_TSearchCriteriaTableViewItem setDataType:];
-[FI_TSearchCriteriaTableViewItem inMenu];
-[FI_TSearchCriteriaTableViewItem setInMenu:];

@end

@interface FI_TSearchCriteriaViewController : FI_TViewController <NSTextFieldDelegate, NSRuleEditorDelegate, TSearchCriteriaSheetDelegate, TMarkTornDown> {
    /* instance variables */
    {TNSWeakPtr<NSObject<TSearchCriteriaViewControllerDelegate>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _criteriaRuleEditorRowsBinder;
    {TNSRef<NSMutableArray, void>="fRef"@"NSMutableArray"} _customFieldsArray;
    {TNSRef<NSArray, void>="fRef"@"NSArray"} _rootSliceAttributes;
    {TNSRef<NSMutableArray<NSMutableDictionary *>, void>="fRef"@"NSMutableArray"} _boundRulesArray;
    {TNSRef<FI_TSearchCriteriaSheetController, void>="fRef"@"FI_TSearchCriteriaSheetController"} _sheetController;
    {TNSRef<FI_TMDUserSearch, void>="fRef"@"FI_TMDUserSearch"} _search;
    B tornDown;
}

@property (T@"NSArray",C,D,N) boundRulesArray;
@property (T@"NSObject<TSearchCriteriaViewControllerDelegate>",W,D) delegate;
@property (TB,GisTornDown,VtornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TSearchCriteriaViewController displayValueForCriterion:];
+[FI_TSearchCriteriaViewController tagNameMatchSlice:];
+[FI_TSearchCriteriaViewController labelMatchSlice:];
+[FI_TSearchCriteriaViewController slicesForTag:andLabel:];
+[FI_TSearchCriteriaViewController sliceForRawQueryString:];
+[FI_TSearchCriteriaViewController queryStringForFolders];
+[FI_TSearchCriteriaViewController queryStringForApplications];
+[FI_TSearchCriteriaViewController queryStringForArchives];
+[FI_TSearchCriteriaViewController queryStringForExecutables];
+[FI_TSearchCriteriaViewController queryStringForWebPages];
+[FI_TSearchCriteriaViewController queryStringForContacts];
+[FI_TSearchCriteriaViewController queryStringForDocuments];
+[FI_TSearchCriteriaViewController queryStringForMessages];
+[FI_TSearchCriteriaViewController queryStringForEvents];
+[FI_TSearchCriteriaViewController queryStringForFonts];
+[FI_TSearchCriteriaViewController queryStringForVideo];
+[FI_TSearchCriteriaViewController queryStringForPDF];
+[FI_TSearchCriteriaViewController queryStringForPresentations];
+[FI_TSearchCriteriaViewController queryStringForSystemPrefs];
+[FI_TSearchCriteriaViewController queryStringForToDo];
+[FI_TSearchCriteriaViewController queryStringForText];
+[FI_TSearchCriteriaViewController queryStringForMusic];
+[FI_TSearchCriteriaViewController queryStringForImages];
+[FI_TSearchCriteriaViewController numberDisplayValueForCriterion:];
+[FI_TSearchCriteriaViewController itemDisplayValueForCriterion:];

/* instance methods */
-[FI_TSearchCriteriaViewController initCommon];
-[FI_TSearchCriteriaViewController viewLoaded];
-[FI_TSearchCriteriaViewController aboutToTearDown];
-[FI_TSearchCriteriaViewController delegate];
-[FI_TSearchCriteriaViewController setDelegate:];
-[FI_TSearchCriteriaViewController criteriaRuleEditor];
-[FI_TSearchCriteriaViewController boundRulesArray];
-[FI_TSearchCriteriaViewController setBoundRulesArray:];
-[FI_TSearchCriteriaViewController search];
-[FI_TSearchCriteriaViewController slices];
-[FI_TSearchCriteriaViewController setSlices:];
-[FI_TSearchCriteriaViewController removeAllSlices];
-[FI_TSearchCriteriaViewController prepareUIForSlices:];
-[FI_TSearchCriteriaViewController setupInitialSlice];
-[FI_TSearchCriteriaViewController unarchivedSliceForRow:];
-[FI_TSearchCriteriaViewController slicesFromPlist:];
-[FI_TSearchCriteriaViewController archivedRowForSlice:];
-[FI_TSearchCriteriaViewController slicesAsPlist];
-[FI_TSearchCriteriaViewController sliceAsPlistForSuggestion:];
-[FI_TSearchCriteriaViewController archivedSliceMatchingFileNameSearch:];
-[FI_TSearchCriteriaViewController archivedSliceMatchingSearchString:];
-[FI_TSearchCriteriaViewController archivedSliceIncludingSpotlightItems];
-[FI_TSearchCriteriaViewController filter];
-[FI_TSearchCriteriaViewController showSystemFiles:];
-[FI_TSearchCriteriaViewController includeNonFinderFiles:];
-[FI_TSearchCriteriaViewController controlValueChanged:];
-[FI_TSearchCriteriaViewController controlTextDidChange:];
-[FI_TSearchCriteriaViewController ruleEditorRowsDidChange:];
-[FI_TSearchCriteriaViewController handleRuleEditorRowsDidChangeNotification];
-[FI_TSearchCriteriaViewController rootChildCountWithRowType:];
-[FI_TSearchCriteriaViewController numberChildCountForItem:];
-[FI_TSearchCriteriaViewController itemChildCount:];
-[FI_TSearchCriteriaViewController rootItemForChild:withRowType:];
-[FI_TSearchCriteriaViewController numberForChild:andCriterion:];
-[FI_TSearchCriteriaViewController itemForChild:andCriterion:];
-[FI_TSearchCriteriaViewController ruleEditor:numberOfChildrenForCriterion:withRowType:];
-[FI_TSearchCriteriaViewController ruleEditor:child:forCriterion:withRowType:];
-[FI_TSearchCriteriaViewController ruleEditor:displayValueForCriterion:inRow:];
-[FI_TSearchCriteriaViewController ruleEditor:parentCriterion:compareCriterion:withLocalizedDisplayValue:toCriterion:withLocalizedDisplayValue:];
-[FI_TSearchCriteriaViewController newDatePickerView];
-[FI_TSearchCriteriaViewController newDateTextField];
-[FI_TSearchCriteriaViewController newNameTextField];
-[FI_TSearchCriteriaViewController newNumberTextField];
-[FI_TSearchCriteriaViewController newLabelPickerView];
-[FI_TSearchCriteriaViewController controlForCriterion:];
-[FI_TSearchCriteriaViewController numberDisplayValueForCriterion:inRow:];
-[FI_TSearchCriteriaViewController pickCustomField:];
-[FI_TSearchCriteriaViewController searchCriteriaSheetDidEnd:attributeNamesInMenu:selectedAttributeName:returnCode:contextInfo:];
-[FI_TSearchCriteriaViewController criteriaCount];
-[FI_TSearchCriteriaViewController configureFor:];
-[FI_TSearchCriteriaViewController showCriteria:];
-[FI_TSearchCriteriaViewController criteriaWithSearchString:nameOnly:];
-[FI_TSearchCriteriaViewController criterionWithSuggestion:];
-[FI_TSearchCriteriaViewController isTornDown];
-[FI_TSearchCriteriaViewController setTornDown:];

@end

@interface FI_TSearchField : NSSearchField

/* instance methods */
-[FI_TSearchField intrinsicContentSize];

@end

@interface FI_TSearchScopeSlice : NSNavBannerView <NSStackViewDelegate> {
    /* instance variables */
    @"NSStackView" _stackView;
    @"FI_TTextField" _searchTextField;
    @"FI_TScopeBarRadioGroupView" _axScopeRadioGroupView;
    @"FI_TButton" _saveButton;
    @"FI_TButton" _plusMinusButton;
    @"FI_TPopUpButton" _scopeDropdown;
    @"NSLayoutConstraint" _scopeDropdownMaxWidthConstraint;
    @"NSLayoutConstraint" _scopeDropdownMinWidthConstraint;
    @"FI_TButton" _genericRadioButton;
    {TNSRef<FI_TButton, void>="fRef"@"FI_TButton"} _genericRadioButtonRetainer;
    {TNSWeakPtr<NSObject<TSearchScopeSliceControllerDelegate>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
}

@property (T@"NSObject<TSearchScopeSliceControllerDelegate>",W,D,N) delegate;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TSearchScopeSlice awakeFromNib];
-[FI_TSearchScopeSlice delegate];
-[FI_TSearchScopeSlice setDelegate:];
-[FI_TSearchScopeSlice stackView:willDetachViews:];
-[FI_TSearchScopeSlice stackView:didReattachViews:];
-[FI_TSearchScopeSlice chooseScopeButton:];
-[FI_TSearchScopeSlice scopeButtonPressed:];
-[FI_TSearchScopeSlice scopeDropdownChanged:];
-[FI_TSearchScopeSlice saveButtonPressed:];
-[FI_TSearchScopeSlice plusMinusButtonPressed:];
-[FI_TSearchScopeSlice newRadioButtonForTitle:tooltip:];
-[FI_TSearchScopeSlice setButtonTitles:andToolTips:];
-[FI_TSearchScopeSlice setSaveButtonEnabled:];
-[FI_TSearchScopeSlice setPlusMinusButtonTitle:];
-[FI_TSearchScopeSlice setPlusMinusButtonEnabled:];
-[FI_TSearchScopeSlice selectButtonAtIndex:];
-[FI_TSearchScopeSlice selectedButtonIndex];
-[FI_TSearchScopeSlice selectedButton];
-[FI_TSearchScopeSlice selectedButtonTitle];
-[FI_TSearchScopeSlice accessibilityIsIgnored];
-[FI_TSearchScopeSlice accessibilityAttributeValue:];

@end

@interface FI_TSearchScopeSliceController : FI_TViewController

@property (T@"NSObject<TSearchScopeSliceControllerDelegate>",W,D) scopeSliceDelegate;

/* instance methods */
-[FI_TSearchScopeSliceController nibName];
-[FI_TSearchScopeSliceController scopeSlice];
-[FI_TSearchScopeSliceController scopeSliceDelegate];
-[FI_TSearchScopeSliceController setScopeSliceDelegate:];
-[FI_TSearchScopeSliceController setButtonTitles:andToolTips:];
-[FI_TSearchScopeSliceController setScopeSelection:];
-[FI_TSearchScopeSliceController scopeSelection];
-[FI_TSearchScopeSliceController currentScopeString];
-[FI_TSearchScopeSliceController setSaveButtonEnabled:];
-[FI_TSearchScopeSliceController setScopePlusMinusButtonEnabled:];
-[FI_TSearchScopeSliceController setScopePlusMinusButtonTitle:];

@end

@interface FI_TSearchSliceController : FI_TViewController <NSTextFieldDelegate, TSearchScopeSliceControllerDelegate, TSearchCriteriaViewControllerDelegate, TMarkTornDown> {
    /* instance variables */
    {TNSRef<NSStackView, void>="fRef"@"NSStackView"} _slicesStackView;
    {TNSRef<FI_TSearchScopeSliceController, void>="fRef"@"FI_TSearchScopeSliceController"} _scopeSliceController;
    {TNSRef<FI_TSearchCriteriaViewController, void>="fRef"@"FI_TSearchCriteriaViewController"} _criteriaController;
    @"NSSearchField" _toolbarSearchField;
    {TNSWeakPtr<FI_TBrowserContainerController, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakContainerController;
    {TNSRef<NSSet, void>="fRef"@"NSSet"} _searchFilterUTIs;
    B _isSaveable;
    B _configuring;
    B tornDown;
}

@property (T@"FI_TBrowserContainerController",W,D,N) containerController;
@property (TB,V_isSaveable) isSaveable;
@property (TB,V_configuring) configuring;
@property (T@"NSSet",C,D) searchFilterUTIs;
@property (TB,GisTornDown,VtornDown) tornDown;
@property (T@"NSString",R,N) currentScopeString;
@property (T@"NSSearchField",R,N) currentSearchField;
@property (TB,R,N) scopeSliceIsVisible;
@property (TB,R,N) criteriaIsCollapsed;
@property (TB,R,N) hasCriteria;
@property (T@"NSDictionary",R,N) userSlices;
@property (T^{TMDQueryAliasNode=^^?{TNSRef<NSMutableDictionary, void>=@}{recursive_mutex={_opaque_pthread_mutex_t=q[56c]}}{map<const TNodeObserver *, std::__1::pair<std::__1::weak_ptr<TNodeObserver>, TObserverStats>, std::__1::less<const TNodeObserver *>, std::__1::allocator<std::__1::pair<const TNodeObserver *const, std::__1::pair<std::__1::weak_ptr<TNodeObserver>, TObserverStats> > > >={__tree<std::__1::__value_type<const TNodeObserver *, std::__1::pair<std::__1::weak_ptr<TNodeObserver>, TObserverStats> >, std::__1::__map_value_compare<const TNodeObserver *, std::__1::__value_type<const TNodeObserver *, std::__1::pair<std::__1::weak_ptr<TNodeObserver>, TObserverStats> >, std::__1::less<const TNodeObserver *>, true>, std::__1::allocator<std::__1::__value_type<const TNodeObserver *, std::__1::pair<std::__1::weak_ptr<TNodeObserver>, TObserverStats> > > >=^{__tree_end_node<std::__1::__tree_node_base<void *> *>}{__compressed_pair<std::__1::__tree_end_node<std::__1::__tree_node_base<void *> *>, std::__1::allocator<std::__1::__tree_node<std::__1::__value_type<const TNodeObserver *, std::__1::pair<std::__1::weak_ptr<TNodeObserver>, TObserverStats> >, void *> > >={__tree_end_node<std::__1::__tree_node_base<void *> *>=^{__tree_node_base<void *>}}}{__compressed_pair<unsigned long, std::__1::__map_value_compare<const TNodeObserver *, std::__1::__value_type<const TNodeObserver *, std::__1::pair<std::__1::weak_ptr<TNodeObserver>, TObserverStats> >, std::__1::less<const TNodeObserver *>, true> >=Q}}}{TFENode=^{OpaqueNodeRef}}{shared_ptr<TEnableObserverAdaptor<TNodeObserver, TCustomNode> >=^{TEnableObserverAdaptor<TNodeObserver, TCustomNode>}^{__shared_weak_count}}B{vector<TMDQueryAliasNode::SearchScopeDefinition, std::__1::allocator<TMDQueryAliasNode::SearchScopeDefinition> >=^{SearchScopeDefinition}^{SearchScopeDefinition}{__compressed_pair<TMDQueryAliasNode::SearchScopeDefinition *, std::__1::allocator<TMDQueryAliasNode::SearchScopeDefinition> >=^{SearchScopeDefinition}}}{vector<TMDQueryAliasNode::SearchScopeDefinition, std::__1::allocator<TMDQueryAliasNode::SearchScopeDefinition> >=^{SearchScopeDefinition}^{SearchScopeDefinition}{__compressed_pair<TMDQueryAliasNode::SearchScopeDefinition *, std::__1::allocator<TMDQueryAliasNode::SearchScopeDefinition> >=^{SearchScopeDefinition}}}{TString={TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >=^{__CFString}}}I{TFENode=^{OpaqueNodeRef}}{TFENode=^{OpaqueNodeRef}}{TFENode=^{OpaqueNodeRef}}{TFENode=^{OpaqueNodeRef}}{TString={TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >=^{__CFString}}}{TString={TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >=^{__CFString}}}{TString={TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >=^{__CFString}}}{TRef<const __CFDictionary *, TRetainReleasePolicy<CFDictionaryRef> >=^{__CFDictionary}}iiBBBBBBBBBBBBBBBB{TFENode=^{OpaqueNodeRef}}i{TRef<const __CFArray *, TRetainReleasePolicy<CFArrayRef> >=^{__CFArray}}{TRef<const __CFArray *, TRetainReleasePolicy<CFArrayRef> >=^{__CFArray}}{TFENode=^{OpaqueNodeRef}}{TMDQueryDefinition={TString={TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >=^{__CFString}}}{TString={TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >=^{__CFString}}}{TRef<const __CFArray *, TRetainReleasePolicy<CFArrayRef> >=^{__CFArray}}{TRef<const __CFArray *, TRetainReleasePolicy<CFArrayRef> >=^{__CFArray}}qI}{TNSWeakPtr<FI_TRunAfterHelper, void>={TNSRef<NSValue, void>=@}}},R,N) queryNode;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TSearchSliceController searchFieldState:];
+[FI_TSearchSliceController setSearchFieldState:withState:];
+[FI_TSearchSliceController copySuggestionsFrom:to:];

/* instance methods */
-[FI_TSearchSliceController initCommon];
-[FI_TSearchSliceController viewLoaded];
-[FI_TSearchSliceController aboutToTearDown];
-[FI_TSearchSliceController searchFilterUTIs];
-[FI_TSearchSliceController setSearchFilterUTIs:];
-[FI_TSearchSliceController containerController];
-[FI_TSearchSliceController setContainerController:];
-[FI_TSearchSliceController toggleSlices];
-[FI_TSearchSliceController scopeSliceIsVisible];
-[FI_TSearchSliceController currentScopeString];
-[FI_TSearchSliceController controlTextDidChange:];
-[FI_TSearchSliceController scopeChanged:index:];
-[FI_TSearchSliceController fieldChanged:nameOnly:];
-[FI_TSearchSliceController saveQuery];
-[FI_TSearchSliceController saveButtonPressed:];
-[FI_TSearchSliceController removeAllCriteriaSlices];
-[FI_TSearchSliceController updateScopePlusMinusButton];
-[FI_TSearchSliceController plusMinusButtonPressed:title:];
-[FI_TSearchSliceController scopeSetByUser:];
-[FI_TSearchSliceController criteriaSliceChange];
-[FI_TSearchSliceController isBackupBrowser];
-[FI_TSearchSliceController setSearchFieldText:];
-[FI_TSearchSliceController clearSearchField];
-[FI_TSearchSliceController addScopeSlice];
-[FI_TSearchSliceController removeScopeSlice];
-[FI_TSearchSliceController setScopeIsVisible:];
-[FI_TSearchSliceController autoEnableScopeSaveButton];
-[FI_TSearchSliceController setScopePlusMinusButtonEnabled:];
-[FI_TSearchSliceController setScopePlusMinusButtonTitle:];
-[FI_TSearchSliceController setToolbarSearchField:];
-[FI_TSearchSliceController currentSearchField];
-[FI_TSearchSliceController userCriteria:];
-[FI_TSearchSliceController userSlices];
-[FI_TSearchSliceController criteriaIsVisible];
-[FI_TSearchSliceController makeCriteriaController];
-[FI_TSearchSliceController addCriteria];
-[FI_TSearchSliceController addSearchStringAndSuggestionsToCriteria];
-[FI_TSearchSliceController removeCriteria];
-[FI_TSearchSliceController criteriaIsCollapsed];
-[FI_TSearchSliceController hasCriteria];
-[FI_TSearchSliceController setCriteriaIsVisible:];
-[FI_TSearchSliceController showDefaultCriteria:];
-[FI_TSearchSliceController setCriteriaTo:];
-[FI_TSearchSliceController setSuggestionFieldScope:];
-[FI_TSearchSliceController setDefaultFileNameOnly:];
-[FI_TSearchSliceController configureForAction:forSearchString:];
-[FI_TSearchSliceController queryNode];
-[FI_TSearchSliceController queryIsCannedSearch];
-[FI_TSearchSliceController appendSearchWhen:toString:];
-[FI_TSearchSliceController searchWhen];
-[FI_TSearchSliceController queryStringForSearchField];
-[FI_TSearchSliceController generateQueryStringForScope:filteredSavedSearch:];
-[FI_TSearchSliceController updateQueryFromUIAndClearContent:];
-[FI_TSearchSliceController updateQueryWithScopeIndex:clearContent:];
-[FI_TSearchSliceController updateQueryWithScope:clearContent:];
-[FI_TSearchSliceController updateUIForAction];
-[FI_TSearchSliceController isSaveable];
-[FI_TSearchSliceController setIsSaveable:];
-[FI_TSearchSliceController configuring];
-[FI_TSearchSliceController setConfiguring:];
-[FI_TSearchSliceController isTornDown];
-[FI_TSearchSliceController setTornDown:];

@end

@interface FI_TSeparatorView : FI_TUpdateLayerView

@property (T@"NSColor",&,N) separatorColor;

/* instance methods */
-[FI_TSeparatorView initCommon];
-[FI_TSeparatorView intrinsicContentSize];
-[FI_TSeparatorView setSeparatorColor:];
-[FI_TSeparatorView separatorColor];

@end

@interface FI_TSharedServerViewController : NSNavSharedServerController <TNodeObserverProtocol> {
    /* instance variables */
    B _waitingToEject;
    {shared_ptr<TNodeObserverCocoaBridge>="__ptr_"^{TNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _nodeObserver;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TSharedServerViewController initWithNibName:bundle:];
-[FI_TSharedServerViewController dealloc];
-[FI_TSharedServerViewController serverNode];
-[FI_TSharedServerViewController networkConnectionState];
-[FI_TSharedServerViewController setNetworkConnectionState:];
-[FI_TSharedServerViewController startObservingNode:];
-[FI_TSharedServerViewController stopObservingNode:];
-[FI_TSharedServerViewController nodeObserver:nodeAdded:toObservedNode:];
-[FI_TSharedServerViewController nodeObserver:nodeChanged:inObservedNode:property:];
-[FI_TSharedServerViewController nodeObserver:nodeDeleted:fromObservedNode:];
-[FI_TSharedServerViewController nodeObserver:openSyncStarted:];
-[FI_TSharedServerViewController nodeObserver:openSyncCompleted:];
-[FI_TSharedServerViewController updateLayout];
-[FI_TSharedServerViewController updateConnectionStateAsSharedServer];
-[FI_TSharedServerViewController updateConnectionStateAsRemoteDisc];
-[FI_TSharedServerViewController updateConnectionState];
-[FI_TSharedServerViewController setRepresentedObject:];
-[FI_TSharedServerViewController connectToSharedServerAs];
-[FI_TSharedServerViewController connectAsButtonClicked:];
-[FI_TSharedServerViewController askToUseODSClicked:];
-[FI_TSharedServerViewController screenShareClicked:];

@end

@interface FI_TSharedSidebarAnimationTimer : NSObject {
    /* instance variables */
    {TNSRef<NSTimer, void>="fRef"@"NSTimer"} _timer;
    {vector<TNSRef<FI_TSidebarViewController, void>, std::__1::allocator<TNSRef<FI_TSidebarViewController, void> > >="__begin_"^{TNSRef<FI_TSidebarViewController, void>}"__end_"^{TNSRef<FI_TSidebarViewController, void>}"__end_cap_"{__compressed_pair<TNSRef<FI_TSidebarViewController, void> *, std::__1::allocator<TNSRef<FI_TSidebarViewController, void> > >="__value_"^{TNSRef<FI_TSidebarViewController, void>}}} _controllers;
    @"FI_TSharedSidebarAnimationTimer" _selfReference;
}

@property (T@"FI_TSharedSidebarAnimationTimer",&,N,V_selfReference) selfReference;

/* instance methods */
-[FI_TSharedSidebarAnimationTimer init];
-[FI_TSharedSidebarAnimationTimer next];
-[FI_TSharedSidebarAnimationTimer add:];
-[FI_TSharedSidebarAnimationTimer remove:];
-[FI_TSharedSidebarAnimationTimer selfReference];
-[FI_TSharedSidebarAnimationTimer setSelfReference:];

@end

@interface FI_TShrinkToFitController : NSObject <NSWindowDelegate> {
    /* instance variables */
    {TNSRef<FI_TShrinkToFitTextView, void>="fRef"@"FI_TShrinkToFitTextView"} _stfTextView;
    {TNSRef<NSWindow, void>="fRef"@"NSWindow"} _parentWindow;
    {TNSRef<NSTimer, void>="fRef"@"NSTimer"} _delayTimer;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _initialText;
    {TNSRef<NSFont, void>="fRef"@"NSFont"} _font;
    {_NSRange="location"Q"length"Q} _selectionRange;
    {CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}} _maxGlobalFrame;
    Q _maxUniChars;
    q _maxNumLines;
    q _alignment;
    q _baseWritingDirection;
    B _disableDeepClickLookUp;
    B _textGrowsUpwards;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _configuredNode;
    {TNSRef<FI_TRenameOperation, void>="fRef"@"FI_TRenameOperation"} _renameOp;
    {TNSWeakPtr<NSObject<TShrinkToFitDelegateProtocol>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
}

@property (T@"FI_TShrinkToFitTextView",R,&,D,N) stfTextView;
@property (T@"NSWindow",R,&,D,N) parentWindow;
@property (T@"FI_TRenameOperation",R,&,D,N) renameOp;
@property (T@"NSObject<TShrinkToFitDelegateProtocol>",W,D,N) delegate;
@property (T@"NSFont",&,D,N) font;
@property (T{CGRect={CGPoint=dd}{CGSize=dd}},N,V_maxGlobalFrame) maxGlobalFrame;
@property (TQ,N,V_maxUniChars) maxUniChars;
@property (Tq,N,V_alignment) alignment;
@property (TB,N,V_textGrowsUpwards) textGrowsUpwards;
@property (Tq,N,V_baseWritingDirection) baseWritingDirection;
@property (TB,R,N) isEditing;
@property (Tq,N) maxNumLines;
@property (TB,N,V_disableDeepClickLookUp) disableDeepClickLookUp;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TShrinkToFitController init];
-[FI_TShrinkToFitController initWithParentWindow:renameOp:delegate:];
-[FI_TShrinkToFitController dealloc];
-[FI_TShrinkToFitController stfTextView];
-[FI_TShrinkToFitController parentWindow];
-[FI_TShrinkToFitController renameOp];
-[FI_TShrinkToFitController delegate];
-[FI_TShrinkToFitController setDelegate:];
-[FI_TShrinkToFitController font];
-[FI_TShrinkToFitController setFont:];
-[FI_TShrinkToFitController configureForNode:];
-[FI_TShrinkToFitController setText:selectionRange:];
-[FI_TShrinkToFitController editingSelectionType];
-[FI_TShrinkToFitController setMaxGlobalFrame:];
-[FI_TShrinkToFitController globalFrame];
-[FI_TShrinkToFitController setTextGrowsUpwards:];
-[FI_TShrinkToFitController textGrowsUpwards];
-[FI_TShrinkToFitController maxNumLines];
-[FI_TShrinkToFitController setMaxNumLines:];
-[FI_TShrinkToFitController setMaxUniChars:];
-[FI_TShrinkToFitController setAlignment:];
-[FI_TShrinkToFitController setBaseWritingDirection:];
-[FI_TShrinkToFitController startEditing:];
-[FI_TShrinkToFitController startEditingViaDelayTimer];
-[FI_TShrinkToFitController stopEditing:];
-[FI_TShrinkToFitController isEditing];
-[FI_TShrinkToFitController windowDidResignKey:];
-[FI_TShrinkToFitController shrinkToFitTextViewAboutToOpen];
-[FI_TShrinkToFitController shrinkToFitTextViewEditingComplete:];
-[FI_TShrinkToFitController shrinkToFitTextViewAboutToClose];
-[FI_TShrinkToFitController nodeForEditing];
-[FI_TShrinkToFitController maxGlobalFrame];
-[FI_TShrinkToFitController maxUniChars];
-[FI_TShrinkToFitController alignment];
-[FI_TShrinkToFitController baseWritingDirection];
-[FI_TShrinkToFitController disableDeepClickLookUp];
-[FI_TShrinkToFitController setDisableDeepClickLookUp:];

@end

@interface FI_TShrinkToFitLayoutManager : NSLayoutManager

/* instance methods */
-[FI_TShrinkToFitLayoutManager rectArrayForCharacterRange:withinSelectedCharacterRange:inTextContainer:rectCount:];

@end

@interface FI_TShrinkToFitScrollView : FI_TScrollView {
    /* instance variables */
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _stfTextViewFrameChangedObvserver;
}

/* instance methods */
-[FI_TShrinkToFitScrollView initWithSTFTextView:];
-[FI_TShrinkToFitScrollView initCommon];
-[FI_TShrinkToFitScrollView accessibilityIsIgnored];
-[FI_TShrinkToFitScrollView viewDidMoveToWindow];
-[FI_TShrinkToFitScrollView sizeToFit];

@end

@interface FI_TShrinkToFitTextView : FI_TTextView {
    /* instance variables */
    {TNSRef<FI_TShrinkToFitWindow, void>="fRef"@"FI_TShrinkToFitWindow"} _stfWindow;
    {TNSRef<NSWindow, void>="fRef"@"NSWindow"} _parentWindow;
    {CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}} _maxGlobalFrame;
    B _textGrowsUpwards;
    Q _maxUniChars;
    q _maxNumLines;
    {TNSWeakPtr<FI_TShrinkToFitController, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakSTFController;
}

@property (T@"NSWindow",&,N) parentWindow;
@property (T{CGRect={CGPoint=dd}{CGSize=dd}},N,V_maxGlobalFrame) maxGlobalFrame;
@property (TB,N,V_textGrowsUpwards) textGrowsUpwards;
@property (TQ,N,V_maxUniChars) maxUniChars;
@property (T@"FI_TShrinkToFitController",W,D,N) stfController;
@property (Tq,N,V_maxNumLines) maxNumLines;

/* instance methods */
-[FI_TShrinkToFitTextView init];
-[FI_TShrinkToFitTextView dealloc];
-[FI_TShrinkToFitTextView parentWindow];
-[FI_TShrinkToFitTextView setParentWindow:];
-[FI_TShrinkToFitTextView stfController];
-[FI_TShrinkToFitTextView setStfController:];
-[FI_TShrinkToFitTextView configureAttributes];
-[FI_TShrinkToFitTextView setConstrainedFrameSize:];
-[FI_TShrinkToFitTextView setString:];
-[FI_TShrinkToFitTextView didChangeText];
-[FI_TShrinkToFitTextView startEditing];
-[FI_TShrinkToFitTextView stopEditing:];
-[FI_TShrinkToFitTextView isEditing];
-[FI_TShrinkToFitTextView shouldChangeTextInRange:replacementString:];
-[FI_TShrinkToFitTextView doCommandBySelector:];
-[FI_TShrinkToFitTextView setFont:];
-[FI_TShrinkToFitTextView setMaxNumLines:];
-[FI_TShrinkToFitTextView setMaxGlobalFrame:];
-[FI_TShrinkToFitTextView setTextGrowsUpwards:];
-[FI_TShrinkToFitTextView setMinSize:];
-[FI_TShrinkToFitTextView setMaxSize:];
-[FI_TShrinkToFitTextView accessibilityAttributeNames];
-[FI_TShrinkToFitTextView accessibilityAttributeValue:];
-[FI_TShrinkToFitTextView accessibilityActionNames];
-[FI_TShrinkToFitTextView _immediateActionAnimationControllerForCharacterAtIndex:withRecognizer:];
-[FI_TShrinkToFitTextView quickLookWithEvent:];
-[FI_TShrinkToFitTextView maxGlobalFrame];
-[FI_TShrinkToFitTextView maxUniChars];
-[FI_TShrinkToFitTextView setMaxUniChars:];
-[FI_TShrinkToFitTextView maxNumLines];
-[FI_TShrinkToFitTextView textGrowsUpwards];

@end

@interface FI_TShrinkToFitWindow : NSPanel {
    /* instance variables */
    {TNSWeakPtr<FI_TShrinkToFitScrollView, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakStfScrollView;
    {TNSWeakPtr<FI_TShrinkToFitTextView, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakStfTextView;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _stfScrollViewFrameChangedObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _stfScrollViewPreferredScrollerStyleDidChangeObserver;
}

@property (T@"FI_TShrinkToFitScrollView",W,D,N) stfScrollView;
@property (T@"FI_TShrinkToFitTextView",W,D,N) stfTextView;

/* instance methods */
-[FI_TShrinkToFitWindow _focusRingThickness];
-[FI_TShrinkToFitWindow initWithSTFTextView:];
-[FI_TShrinkToFitWindow stfScrollView];
-[FI_TShrinkToFitWindow setStfScrollView:];
-[FI_TShrinkToFitWindow stfTextView];
-[FI_TShrinkToFitWindow setStfTextView:];
-[FI_TShrinkToFitWindow canBecomeKeyWindow];
-[FI_TShrinkToFitWindow _canBecomeSecondaryKeyWindow];
-[FI_TShrinkToFitWindow _resignKeyFocus];
-[FI_TShrinkToFitWindow accessibilityIsIgnored];
-[FI_TShrinkToFitWindow sizeToFit];
-[FI_TShrinkToFitWindow calcGlobalFrame];
-[FI_TShrinkToFitWindow validateMenuItem:];
-[FI_TShrinkToFitWindow undo:];

@end

@interface FI_TSidebarItemCell : NSTableCellView {
    /* instance variables */
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _node;
    B _selected;
    i _actionKind;
    B _isEditing;
    B _enabled;
    @"FI_TMouseOverButton" _button;
    {function<NSImage *(bool, bool, bool, NSTableViewRowSizeStyle, double)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<NSImage *(bool, bool, bool, NSTableViewRowSizeStyle, double)>}} _iconGetter;
}

@property (TB,N,V_selected) selected;
@property (Ti,R,N,V_actionKind) actionKind;
@property (TB,N,V_isEditing) isEditing;
@property (T@"NSImage",R,&,N) image;
@property (T@"NSString",R,&,N) name;
@property (TB,D,N,GisEnabled) enabled;
@property (T@"FI_TMouseOverButton",&,V_button) button;

/* class methods */
+[FI_TSidebarItemCell makeSidebarItemCellForView:];
+[FI_TSidebarItemCell prefersTrackingUntilMouseUp];
+[FI_TSidebarItemCell frameRateMicroseconds];
+[FI_TSidebarItemCell roughActionButtonRectForCell:];
+[FI_TSidebarItemCell nodeForItem:];
+[FI_TSidebarItemCell drawSidebarIcon:inRect:inContext:highlighted:];

/* instance methods */
-[FI_TSidebarItemCell initWithFrame:];
-[FI_TSidebarItemCell prepareForReuse];
-[FI_TSidebarItemCell finishAddingActionButtonIfNeeded:];
-[FI_TSidebarItemCell updateNameAndIcon];
-[FI_TSidebarItemCell addProgressViewIfNeeded];
-[FI_TSidebarItemCell removeProgressViewIfNeeded];
-[FI_TSidebarItemCell setAction:];
-[FI_TSidebarItemCell updateAction:];
-[FI_TSidebarItemCell setRowSizeStyle:];
-[FI_TSidebarItemCell finishMakingWithNode:actionKind:iconGetter:];
-[FI_TSidebarItemCell dealloc];
-[FI_TSidebarItemCell dataForIdentifier:];
-[FI_TSidebarItemCell description];
-[FI_TSidebarItemCell isZone];
-[FI_TSidebarItemCell name];
-[FI_TSidebarItemCell optimalWidthForHeight:];
-[FI_TSidebarItemCell actionButtonMouseState];
-[FI_TSidebarItemCell hasActionButton];
-[FI_TSidebarItemCell startAnimatingIfNeeded];
-[FI_TSidebarItemCell stopAnimatingIfNeeded];
-[FI_TSidebarItemCell accessibilityAttributeNames];
-[FI_TSidebarItemCell accessibilityAttributeValue:];
-[FI_TSidebarItemCell accessibilityIsAttributeSettable:];
-[FI_TSidebarItemCell accessibilityActionNames];
-[FI_TSidebarItemCell accessibilityActionDescription:];
-[FI_TSidebarItemCell accessibilityPerformAction:];
-[FI_TSidebarItemCell isHighlighted];
-[FI_TSidebarItemCell imageSize];
-[FI_TSidebarItemCell titleRectForBounds:];
-[FI_TSidebarItemCell imageRectForBounds:];
-[FI_TSidebarItemCell setStringValue:];
-[FI_TSidebarItemCell isEnabled];
-[FI_TSidebarItemCell setEnabled:];
-[FI_TSidebarItemCell image];
-[FI_TSidebarItemCell _imageViewFrame];
-[FI_TSidebarItemCell _textFieldFrame];
-[FI_TSidebarItemCell layoutDetails];
-[FI_TSidebarItemCell viewWillDraw];
-[FI_TSidebarItemCell updateLayer];
-[FI_TSidebarItemCell nextAnimationFrame];
-[FI_TSidebarItemCell selected];
-[FI_TSidebarItemCell setSelected:];
-[FI_TSidebarItemCell actionKind];
-[FI_TSidebarItemCell isEditing];
-[FI_TSidebarItemCell setIsEditing:];
-[FI_TSidebarItemCell button];
-[FI_TSidebarItemCell setButton:];

@end

@interface FI_TSidebarScrollView : NSScrollView

@end

@interface FI_TSidebarSplitViewController : NSSplitViewController {
    /* instance variables */
    {TNSRef<NSSplitViewItem, void>="fRef"@"NSSplitViewItem"} _browserSplitViewItem;
    {TNSRef<FI_TBrowserViewContainerController, void>="fRef"@"FI_TBrowserViewContainerController"} _browserViewContainerController;
    {TNSRef<NSSplitViewItem, void>="fRef"@"NSSplitViewItem"} _sidebarSplitViewItem;
    {TNSRef<FI_TSidebarViewController, void>="fRef"@"FI_TSidebarViewController"} _sidebarViewController;
    d _sidebarColumnWidthCache;
    B _snapToOptimalSidebarWidth;
    q _mediaBrowserShownTypes;
    d _minimumSidebarWidthCache;
    B _bumpedIn;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _sidebarPreferredScrollerStyleObserver;
    B _isSidebarCollapsed;
    B _shouldPersistContainerSidebarWidth;
    B _springLoaded;
}

@property (T@"NSSplitViewItem",R,D,N) sidebarSplitViewItem;
@property (T@"FI_TSplitView",&,D) splitView;
@property (T@"FI_TSidebarViewController",R) sidebarViewController;
@property (T@"NSView",R,D) browserColumnView;
@property (T@"FI_TBrowserViewContainerController",R) browserViewContainerController;
@property (TB,R,D,N) isSidebarColumnCollapsed;
@property (TB,N,V_shouldPersistContainerSidebarWidth) shouldPersistContainerSidebarWidth;
@property (TB,N,GisSpringLoaded,V_springLoaded) springLoaded;

/* class methods */
+[FI_TSidebarSplitViewController keyPathsForValuesAffectingIsSidebarColumnCollapsed];

/* instance methods */
-[FI_TSidebarSplitViewController initWithFrame:initialSidebarWidth:containerLayoutManager:browserContainerController:];
-[FI_TSidebarSplitViewController aboutToTearDown];
-[FI_TSidebarSplitViewController splitView];
-[FI_TSidebarSplitViewController setSplitView:];
-[FI_TSidebarSplitViewController updateHoldingPriorities];
-[FI_TSidebarSplitViewController browserViewContainerController];
-[FI_TSidebarSplitViewController browserColumnView];
-[FI_TSidebarSplitViewController addBrowserColumnWithContainerLayoutManager:];
-[FI_TSidebarSplitViewController sidebarSplitViewItem];
-[FI_TSidebarSplitViewController sidebarColumnView];
-[FI_TSidebarSplitViewController sidebarViewController];
-[FI_TSidebarSplitViewController isSidebarColumnCollapsed];
-[FI_TSidebarSplitViewController expandSidebarColumn];
-[FI_TSidebarSplitViewController collapseSidebarColumn];
-[FI_TSidebarSplitViewController setSidebarColumnCollapsed:];
-[FI_TSidebarSplitViewController addSidebarColumn:initialWidth:containerLayoutManager:];
-[FI_TSidebarSplitViewController removeSidebarColumn];
-[FI_TSidebarSplitViewController setSpringLoaded:];
-[FI_TSidebarSplitViewController sidebarColumnFrameInWindow:];
-[FI_TSidebarSplitViewController computeOptimalInitialWidthAfterFullPopulation];
-[FI_TSidebarSplitViewController sidebarColumnWidth];
-[FI_TSidebarSplitViewController sidebarColumnExpandedWidth];
-[FI_TSidebarSplitViewController sidebarColumnOptimalSize];
-[FI_TSidebarSplitViewController setSidebarColumnWidth:];
-[FI_TSidebarSplitViewController saveSidebarColumnWidthToDisk:didUserResizeSidebar:];
-[FI_TSidebarSplitViewController setMediaBrowserShownTypes:];
-[FI_TSidebarSplitViewController setHidesSharedItems:];
-[FI_TSidebarSplitViewController hidesSharedSharedItems];
-[FI_TSidebarSplitViewController removeNodeFromSidebar:];
-[FI_TSidebarSplitViewController updateSidebarSelectionForCurrentTarget];
-[FI_TSidebarSplitViewController updateSidebarSelectionForTarget:];
-[FI_TSidebarSplitViewController selectedSidebarNode];
-[FI_TSidebarSplitViewController lockOverlayScrollersToHiddenState];
-[FI_TSidebarSplitViewController unlockOverlayScrollerState];
-[FI_TSidebarSplitViewController hideSidebarOverlayScrollers];
-[FI_TSidebarSplitViewController newSidebarImageForFullScreenAnimation:];
-[FI_TSidebarSplitViewController newSidebarImageForFullScreenAnimationInitialCoverWindow:];
-[FI_TSidebarSplitViewController splitViewDidResizeSubviews:];
-[FI_TSidebarSplitViewController splitView:constrainSplitPosition:ofSubviewAt:];
-[FI_TSidebarSplitViewController shouldPersistContainerSidebarWidth];
-[FI_TSidebarSplitViewController setShouldPersistContainerSidebarWidth:];
-[FI_TSidebarSplitViewController isSpringLoaded];

@end

@interface FI_TSidebarView : NSOutlineView {
    /* instance variables */
    B _shouldHandleCommandClickOnMouseUp;
    B _keyOnMouseDown;
    B _shouldCancelPendingInvoke;
    B _handlingCmdMouseDown;
    B _handlingItemClick;
    B _suppressSelectionClearForScreenCapture;
    {TNSRef<FI_TTableViewShrinkToFitController, void>="fRef"@"FI_TTableViewShrinkToFitController"} _stfController;
}

@property (T@"<TSidebarViewDelegate>",D) delegate;
@property (TB,N,V_shouldHandleCommandClickOnMouseUp) shouldHandleCommandClickOnMouseUp;
@property (TB,N,V_shouldCancelPendingInvoke) shouldCancelPendingInvoke;
@property (TB,N,V_keyOnMouseDown) keyOnMouseDown;
@property (TB,N,V_handlingItemClick) handlingItemClick;
@property (TB,N,V_suppressSelectionClearForScreenCapture) suppressSelectionClearForScreenCapture;

/* instance methods */
-[FI_TSidebarView initWithFrame:];
-[FI_TSidebarView initWithCoder:];
-[FI_TSidebarView dealloc];
-[FI_TSidebarView controller];
-[FI_TSidebarView delegate];
-[FI_TSidebarView setDelegate:];
-[FI_TSidebarView wantsUpdateLayer];
-[FI_TSidebarView makeViewWithIdentifier:owner:];
-[FI_TSidebarView setRowSizeStyle:];
-[FI_TSidebarView acceptsFirstResponder];
-[FI_TSidebarView nodeForRow:];
-[FI_TSidebarView mouseDown:];
-[FI_TSidebarView quickLookWithEvent:];
-[FI_TSidebarView deselectRow:];
-[FI_TSidebarView mouseDraggedWorkaround];
-[FI_TSidebarView mouseDragged:];
-[FI_TSidebarView rowHit:];
-[FI_TSidebarView accessibilitySetValue:forAttribute:];
-[FI_TSidebarView updateDraggingItemsForDrag:];
-[FI_TSidebarView draggingEntered:];
-[FI_TSidebarView draggingExited:];
-[FI_TSidebarView draggingEnded:];
-[FI_TSidebarView _wantsUserCancelledOperationForDraggingSession:];
-[FI_TSidebarView cancelPendingInvoke];
-[FI_TSidebarView stfEditorController];
-[FI_TSidebarView _drawClearForSelectionArea];
-[FI_TSidebarView viewDidMoveToWindow];
-[FI_TSidebarView selectionRect];
-[FI_TSidebarView shouldHandleCommandClickOnMouseUp];
-[FI_TSidebarView setShouldHandleCommandClickOnMouseUp:];
-[FI_TSidebarView shouldCancelPendingInvoke];
-[FI_TSidebarView setShouldCancelPendingInvoke:];
-[FI_TSidebarView keyOnMouseDown];
-[FI_TSidebarView setKeyOnMouseDown:];
-[FI_TSidebarView handlingItemClick];
-[FI_TSidebarView setHandlingItemClick:];
-[FI_TSidebarView suppressSelectionClearForScreenCapture];
-[FI_TSidebarView setSuppressSelectionClearForScreenCapture:];

@end

@interface FI_TSidebarViewController : FI_TViewController <NSOutlineViewDataSource, TSidebarViewDelegate, NSMenuDelegate, ISpawnOriginDelegateProtocol, QLSeamlessCloserDelegate, TMarkTornDown> {
    /* instance variables */
    @"FI_TSidebarView" _sidebarView;
    {TNSWeakPtr<FI_TBrowserContainerController, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakContainerController;
    {vector<TSidebarZone, std::__1::allocator<TSidebarZone> >="__begin_"^i"__end_"^i"__end_cap_"{__compressed_pair<TSidebarZone *, std::__1::allocator<TSidebarZone> >="__value_"^i}} _localDataSourceCopyZones;
    {map<TSidebarZone, TFENodeVector, std::__1::less<TSidebarZone>, std::__1::allocator<std::__1::pair<const TSidebarZone, TFENodeVector> > >="__tree_"{__tree<std::__1::__value_type<TSidebarZone, TFENodeVector>, std::__1::__map_value_compare<TSidebarZone, std::__1::__value_type<TSidebarZone, TFENodeVector>, std::__1::less<TSidebarZone>, true>, std::__1::allocator<std::__1::__value_type<TSidebarZone, TFENodeVector> > >="__begin_node_"^{__tree_end_node<std::__1::__tree_node_base<void *> *>}"__pair1_"{__compressed_pair<std::__1::__tree_end_node<std::__1::__tree_node_base<void *> *>, std::__1::allocator<std::__1::__tree_node<std::__1::__value_type<TSidebarZone, TFENodeVector>, void *> > >="__value_"{__tree_end_node<std::__1::__tree_node_base<void *> *>="__left_"^{__tree_node_base<void *>}}}"__pair3_"{__compressed_pair<unsigned long, std::__1::__map_value_compare<TSidebarZone, std::__1::__value_type<TSidebarZone, TFENodeVector>, std::__1::less<TSidebarZone>, true> >="__value_"Q}}} _localDataSourceCopy;
    B _observingShared;
    B _repopulating;
    B _suppressSelectionUpdate;
    B _selectionChangingProgramatically;
    B _suspendRepopulation;
    B _suspendedRepopulationPending;
    B _restoringExpandedState;
    B _drawForChasingArrowAnimationFrame;
    B _animationsSuspended;
    q _runningAnimationFrame;
    i _dragClickStartZone;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _privateDragNode;
    B _privateDrag;
    {CGPoint="x"d"y"d} _dragStartGlobalPoint;
    d _dragStartTime;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _nodeToIncludeInDrop;
    B _isCurrentDragARemove;
    d _optimalWidthCache;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _sidebarUpdateCallback;
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _animatedCells;
    {vector<TNSRef<NSWindow, void>, std::__1::allocator<TNSRef<NSWindow, void> > >="__begin_"^{TNSRef<NSWindow, void>}"__end_"^{TNSRef<NSWindow, void>}"__end_cap_"{__compressed_pair<TNSRef<NSWindow, void> *, std::__1::allocator<TNSRef<NSWindow, void> > >="__value_"^{TNSRef<NSWindow, void>}}} _animatedCellViews;
    q _rowSizeStyleForOptimalWidthCache;
    Q _mediaBrowserShownTypes;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _nodeBeingClicked;
    {TNSRef<NSMutableIndexSet, void>="fRef"@"NSMutableIndexSet"} _hiddenZones;
    {vector<TNotificationCenterObserver, std::__1::allocator<TNotificationCenterObserver> >="__begin_"^{TNotificationCenterObserver}"__end_"^{TNotificationCenterObserver}"__end_cap_"{__compressed_pair<TNotificationCenterObserver *, std::__1::allocator<TNotificationCenterObserver> >="__value_"^{TNotificationCenterObserver}}} _notificationCenterObservers;
    {TNSRef<FI_TICloudProgressObserver, void>="fRef"@"FI_TICloudProgressObserver"} _iCloudObserver;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _iCloudStatusBinder;
    d _iCloudCompletionPercentage;
    {TNSRef<FI_TContainerLayoutManager, void>="fRef"@"FI_TContainerLayoutManager"} _containerLayoutManager;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _contentInsetsDidChangeObserver;
    B _recentlyOnActiveSpaceCache;
    d _recentlyOnActiveSpaceCacheLastCheck;
    B _isTornDown;
}

@property (T@"FI_TContainerLayoutManager",&,D,N) containerLayoutManager;
@property (T@"FI_TBrowserContainerController",R,W,D,N) containerController;
@property (TB,N,V_restoringExpandedState) restoringExpandedState;
@property (Td,N,V_iCloudCompletionPercentage) iCloudCompletionPercentage;
@property (TB,GisTornDown,V_isTornDown) tornDown;
@property (T@"FI_TSidebarView",R) sidebar;
@property (Td,R) minimumSidebarWidth;
@property (T{TFENode=^{OpaqueNodeRef}},R) containerSidebarTarget;
@property (TB,R) isBackupBrowser;
@property (TB,R) isSnapshotImageBrowser;
@property (T{TFENode=^{OpaqueNodeRef}},N) selectedNode;
@property (Td,R) optimalWidth;
@property (Td,R) optimalHeight;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TSidebarViewController defaultSidebarWidth];
+[FI_TSidebarViewController addToAnimationTimerQueue:];
+[FI_TSidebarViewController removeFromAnimationTimerQueue:];
+[FI_TSidebarViewController iconForCategory:optionalSize:];

/* instance methods */
-[FI_TSidebarViewController init:frame:containerLayoutManager:];
-[FI_TSidebarViewController dealloc];
-[FI_TSidebarViewController sidebar];
-[FI_TSidebarViewController isSidebarCachingBrowser];
-[FI_TSidebarViewController initialSidebarPopulation];
-[FI_TSidebarViewController viewLoaded];
-[FI_TSidebarViewController minimumSidebarWidth];
-[FI_TSidebarViewController addedToWindow];
-[FI_TSidebarViewController removedFromWindow];
-[FI_TSidebarViewController nibName];
-[FI_TSidebarViewController aboutToTearDown];
-[FI_TSidebarViewController updateSelectionForTarget:];
-[FI_TSidebarViewController updateSelectionForCurrentTarget];
-[FI_TSidebarViewController containerSidebarTarget];
-[FI_TSidebarViewController updateSubviewContentInsets:];
-[FI_TSidebarViewController containerController];
-[FI_TSidebarViewController setContainerController:];
-[FI_TSidebarViewController containerLayoutManager];
-[FI_TSidebarViewController setContainerLayoutManager:];
-[FI_TSidebarViewController nodeShouldAnimate:];
-[FI_TSidebarViewController shouldAnimateOverlay];
-[FI_TSidebarViewController removeOverlayWindowAtIndex:];
-[FI_TSidebarViewController hideAnimationOverlayWindowForNode:];
-[FI_TSidebarViewController stopAnimating:];
-[FI_TSidebarViewController stopAllAnimations];
-[FI_TSidebarViewController isSidebarCollapsed];
-[FI_TSidebarViewController nextAnimationFrameForCell:];
-[FI_TSidebarViewController wasRecentlyOnActiveSpace];
-[FI_TSidebarViewController runAnimationFrameDetails];
-[FI_TSidebarViewController nextAnimationFrame];
-[FI_TSidebarViewController startAnimating:];
-[FI_TSidebarViewController updateAnimationStateForNode:startOnly:];
-[FI_TSidebarViewController localZones];
-[FI_TSidebarViewController localDataSourceCopy];
-[FI_TSidebarViewController startOrStopAnimations];
-[FI_TSidebarViewController nodeForClick];
-[FI_TSidebarViewController isBackupBrowser];
-[FI_TSidebarViewController isSnapshotImageBrowser];
-[FI_TSidebarViewController quicklyCheckIfNode:isDimmed:];
-[FI_TSidebarViewController isDimmed:];
-[FI_TSidebarViewController canTarget:];
-[FI_TSidebarViewController sidebarNode:inZone:];
-[FI_TSidebarViewController privateDrag];
-[FI_TSidebarViewController validateMenuItem:];
-[FI_TSidebarViewController globalZoomRectForNode:];
-[FI_TSidebarViewController zoomImageForNode:contentRect:];
-[FI_TSidebarViewController window];
-[FI_TSidebarViewController seamlessCloserSourceFrameOnScreenForPreviewItem:];
-[FI_TSidebarViewController seamlessCloserTransitionImageForPreviewItem:contentRect:];
-[FI_TSidebarViewController optimalHeight];
-[FI_TSidebarViewController optimalWidthNoScrollbar];
-[FI_TSidebarViewController optionalScrollbarWidth];
-[FI_TSidebarViewController optimalWidthForZone:];
-[FI_TSidebarViewController optimalWidth];
-[FI_TSidebarViewController idealContentSize];
-[FI_TSidebarViewController invalidateOptimalWidthCache];
-[FI_TSidebarViewController setSidebarUpdateCallback:];
-[FI_TSidebarViewController cellAtRow:];
-[FI_TSidebarViewController rowIndexForNode:inZone:];
-[FI_TSidebarViewController rowIndexForItem:inZone:includeProxyNodeMatch:];
-[FI_TSidebarViewController rowForNode:];
-[FI_TSidebarViewController rowForNode:inZone:];
-[FI_TSidebarViewController cellForNode:];
-[FI_TSidebarViewController removeNode:];
-[FI_TSidebarViewController handleQuickLookWithEvent:];
-[FI_TSidebarViewController rowHit:];
-[FI_TSidebarViewController axRowHit:];
-[FI_TSidebarViewController setMediaBrowserShownTypes:];
-[FI_TSidebarViewController hidesSharedItems];
-[FI_TSidebarViewController setHidesSharedItems:];
-[FI_TSidebarViewController selectedNode];
-[FI_TSidebarViewController setSelectedNode:];
-[FI_TSidebarViewController isZoneHidden:];
-[FI_TSidebarViewController finishUpdatingCellAndAddProgressIfNeeded:forAction:progress:];
-[FI_TSidebarViewController setProgressPercentage:ifApplies:initial:];
-[FI_TSidebarViewController setICloudCompletionPercentage:];
-[FI_TSidebarViewController indeterminateProgressImage];
-[FI_TSidebarViewController buttonImage:forActionKind:mouseState:node:];
-[FI_TSidebarViewController sharedSectionVisibilityChanged];
-[FI_TSidebarViewController nodeForItem:];
-[FI_TSidebarViewController nodeForItemAt:inZone:];
-[FI_TSidebarViewController zoneList:];
-[FI_TSidebarViewController zoneItemForKind:];
-[FI_TSidebarViewController zoneForItem:];
-[FI_TSidebarViewController isZoneExpanded:];
-[FI_TSidebarViewController expandCollapseZone:expand:];
-[FI_TSidebarViewController expandCollapseZoneKind:expand:];
-[FI_TSidebarViewController preferenceKeyForZone:];
-[FI_TSidebarViewController saveGlobalDisclosedState:];
-[FI_TSidebarViewController globalDisclosedStateForZone:];
-[FI_TSidebarViewController updateZoneExpandedState];
-[FI_TSidebarViewController reloadOneZone:zoneKind:];
-[FI_TSidebarViewController locationsNodes];
-[FI_TSidebarViewController reloadZone:];
-[FI_TSidebarViewController updateZoneListToMatchPrefs:];
-[FI_TSidebarViewController reloadContentsReadZoneOrderFromPrefs:zone:];
-[FI_TSidebarViewController loadContentsReadZoneOrderFromPrefs:];
-[FI_TSidebarViewController zoneIndexInController:];
-[FI_TSidebarViewController zoneIndexInDataSourceCopy:];
-[FI_TSidebarViewController unloadContents];
-[FI_TSidebarViewController unloadContentsForZone:];
-[FI_TSidebarViewController repopulateReadZoneOrderFromPrefs:];
-[FI_TSidebarViewController repopulateReadZoneOrderFromPrefs:zone:];
-[FI_TSidebarViewController cellFrameForNode:];
-[FI_TSidebarViewController outlineView:numberOfChildrenOfItem:];
-[FI_TSidebarViewController outlineView:child:ofItem:];
-[FI_TSidebarViewController outlineView:isItemExpandable:];
-[FI_TSidebarViewController outlineView:objectValueForTableColumn:byItem:];
-[FI_TSidebarViewController actionForNode:dimmed:];
-[FI_TSidebarViewController finishUpdatingCell:forAction:];
-[FI_TSidebarViewController outlineView:viewForTableColumn:item:];
-[FI_TSidebarViewController makeCellViewForDrag:];
-[FI_TSidebarViewController itemIsZoneHeader:];
-[FI_TSidebarViewController updatePasteboardToMatchDragState:dropNode:dragRemove:];
-[FI_TSidebarViewController outlineView:writeItems:toPasteboard:];
-[FI_TSidebarViewController validateNoZoneDrop];
-[FI_TSidebarViewController tagURLForSingleTagOnPasteboard:];
-[FI_TSidebarViewController tagNameFromURL:];
-[FI_TSidebarViewController isSingleTagOnPasteboard:];
-[FI_TSidebarViewController draggedNode];
-[FI_TSidebarViewController outlineView:validateDrop:proposedItem:proposedChildIndex:];
-[FI_TSidebarViewController acceptHeaderDrop:childIndex:];
-[FI_TSidebarViewController outlineView:acceptDrop:item:childIndex:];
-[FI_TSidebarViewController isDragInsideView];
-[FI_TSidebarViewController isDragOverMenuBar];
-[FI_TSidebarViewController isDragOverDock];
-[FI_TSidebarViewController dragPastRemovalThresholdDistance:];
-[FI_TSidebarViewController dragPastSidebarEdgeThresholdDistance:];
-[FI_TSidebarViewController draggingLongEnough];
-[FI_TSidebarViewController dragShouldRemove];
-[FI_TSidebarViewController updateCursorToMatchDragPoofState];
-[FI_TSidebarViewController updatePasteboardToMatchDragStateIfNeeded];
-[FI_TSidebarViewController outlineView:draggedImage:movedTo:];
-[FI_TSidebarViewController outlineView:draggingSession:willBeginAtPoint:forItems:];
-[FI_TSidebarViewController outlineView:draggingEndedAt:operation:];
-[FI_TSidebarViewController sidebarView:draggingEntered:];
-[FI_TSidebarViewController sidebarView:draggingExited:];
-[FI_TSidebarViewController sidebarView:draggingEnded:];
-[FI_TSidebarViewController outlineViewShouldSlideBackAfterDragFailed:];
-[FI_TSidebarViewController outlineView:isGroupItem:];
-[FI_TSidebarViewController outlineView:shouldSelectItem:];
-[FI_TSidebarViewController outlineView:shouldEditTableColumn:item:];
-[FI_TSidebarViewController outlineViewItemWillExpand:];
-[FI_TSidebarViewController outlineViewItemDidExpand:];
-[FI_TSidebarViewController outlineViewItemDidCollapse:];
-[FI_TSidebarViewController outlineViewSelectionDidChange:];
-[FI_TSidebarViewController handleItemsAddedRemovedReordered:];
-[FI_TSidebarViewController handleItemsChanged:];
-[FI_TSidebarViewController preferencesUpdated:];
-[FI_TSidebarViewController restoringExpandedState];
-[FI_TSidebarViewController setRestoringExpandedState:];
-[FI_TSidebarViewController iCloudCompletionPercentage];
-[FI_TSidebarViewController isTornDown];
-[FI_TSidebarViewController setTornDown:];

@end

@interface FI_TSimpleStdAlertSheetClient : NSObject <TStdAlertSheetClientProtocol>

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TSimpleStdAlertSheetClient stdAlertSheetOKButtonPressed];

@end

@interface FI_TSizeAndKindFormatter : FI_TSizeToFitFormatter

/* instance methods */
-[FI_TSizeAndKindFormatter stringForObjectValue:];

@end

@interface FI_TSizePropertyExtractor : FI_IPropertySizeExtractor {
    /* instance variables */
    I _property;
}

/* instance methods */
-[FI_TSizePropertyExtractor initWithProperty:];
-[FI_TSizePropertyExtractor defaultValue];
-[FI_TSizePropertyExtractor needsUpdateForProperty:];
-[FI_TSizePropertyExtractor extractValueFromNode:];
-[FI_TSizePropertyExtractor isWaitingForPendingNode:];
-[FI_TSizePropertyExtractor computeValue];

@end

@interface FI_TSizeToFitFormatter : NSFormatter {
    /* instance variables */
    {TNSRef<NSDictionary, void>="fRef"@"NSDictionary"} _attributes;
    {CGSize="width"d"height"d} _size;
}

@property (T{CGSize=dd},N,V_size) size;

/* instance methods */
-[FI_TSizeToFitFormatter updatedSize:attributes:];
-[FI_TSizeToFitFormatter measure:];
-[FI_TSizeToFitFormatter fits:];
-[FI_TSizeToFitFormatter getObjectValue:forString:errorDescription:];
-[FI_TSizeToFitFormatter size];
-[FI_TSizeToFitFormatter setSize:];

@end

@interface FI_TSlicesInterpreter : NSObject

/* class methods */
+[FI_TSlicesInterpreter sharedSlicesInterpreter];
+[FI_TSlicesInterpreter slicesForTag:andLabel:];
+[FI_TSlicesInterpreter sliceForRawQueryString:];

/* instance methods */
-[FI_TSlicesInterpreter queryStringDictionaryForCriterion:withDisplayValue:intoDictionary:];
-[FI_TSlicesInterpreter queryStringForParts:searchSystemFiles:fileNameOnly:searchNonFinderFiles:skipOuterParentheses:subRows:];
-[FI_TSlicesInterpreter queryDictionaryForRow:searchSystemFiles:fileNameOnly:searchNonFinderFiles:skipOuterParentheses:];
-[FI_TSlicesInterpreter queryStringForRules:searchSystemFiles:fileNameOnly:searchNonFinderFiles:];
-[FI_TSlicesInterpreter searchForRules:];

@end

@interface FI_TSplitView : NSSplitView {
    /* instance variables */
    d _dividerThickness;
}

@property (Td,D) dividerThickness;

/* instance methods */
-[FI_TSplitView initWithCoder:];
-[FI_TSplitView initWithFrame:];
-[FI_TSplitView initCommon];
-[FI_TSplitView dividerThickness];
-[FI_TSplitView setDividerThickness:];
-[FI_TSplitView subviewAtIndex:];
-[FI_TSplitView sizeOfSubviewAtIndex:];
-[FI_TSplitView positionOfDividerAtIndex:];
-[FI_TSplitView animatePosition:ofDividerAtIndex:];
-[FI_TSplitView viewDidEndLiveResize];
-[FI_TSplitView isOpaque];
-[FI_TSplitView _resetUserPreferredThicknessAfterUserResizeWithDelay];

@end

@interface FI_TSplitViewController : FI_TViewController <NSSplitViewDelegate>

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TSplitViewController dealloc];
-[FI_TSplitViewController splitView];
-[FI_TSplitViewController splitViewNoLoad];
-[FI_TSplitViewController isVertical];

@end

@interface FI_TSpotlightMetaDataController : FI_IPropertyValueController {
    /* instance variables */
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _spotlightMetaDataBinder;
}

/* instance methods */
-[FI_TSpotlightMetaDataController aboutToTearDown];
-[FI_TSpotlightMetaDataController spotlightMetaDataView];
-[FI_TSpotlightMetaDataController flush];
-[FI_TSpotlightMetaDataController setView:];
-[FI_TSpotlightMetaDataController handleNodeMDAttributesChanged:attributes:isDisplayAttributes:];

@end

@interface FI_TSpotlightMetaDataStackView : FI_TUpdateLayerView {
    /* instance variables */
    {TNSRef<NSStackView, void>="fRef"@"NSStackView"} _stackView;
    {TNSRef<NSArray<NSString *>, void>="fRef"@"NSArray"} _metaDataOrder;
    {TNSRef<NSSet<NSString *>, void>="fRef"@"NSSet"} _filteredMetadata;
    B _filterActive;
    q _hiddenAttributesCountDelta;
    {TNSRef<NSDictionary<NSString *,FI_TNodesAndValues *>, void>="fRef"@"NSDictionary"} _spotlightMetaData;
    d _interRowGap;
    Q _maxAttributesToDisplay;
    B _addLabelSuffix;
    B _showAttributesWithNoData;
    @"FI_TTitleAndValueView" _genericTitleAndValueView;
    {TNSRef<NSView, void>="fRef"@"NSView"} _viewForTitleWidth;
    {TNSRef<NSMutableArray<NSView *>, void>="fRef"@"NSMutableArray"} _filterViews;
    B _populateForAnimating;
    B _useRelativeDates;
    B _centerAligned;
}

@property (T@"NSDictionary",&,D,N) spotlightMetaData;
@property (T@"NSArray",&,D,N) metaDataOrder;
@property (T@"NSSet",&,D,N) filteredMetadata;
@property (TB,N,GisFilterActive,V_filterActive) filterActive;
@property (Tq,R,N,V_hiddenAttributesCountDelta) hiddenAttributesCountDelta;
@property (Td,N,V_interRowGap) interRowGap;
@property (TQ,N,V_maxAttributesToDisplay) maxAttributesToDisplay;
@property (TQ,R,D,N) numRows;
@property (TB,N,V_addLabelSuffix) addLabelSuffix;
@property (TB,N,V_showAttributesWithNoData) showAttributesWithNoData;
@property (T@"NSView",&,D,N) viewForTitleWidth;
@property (TB,N,V_useRelativeDates) useRelativeDates;
@property (T@"NSStackView",R,&,N) stackView;
@property (TB,R,N,V_centerAligned) centerAligned;

/* instance methods */
-[FI_TSpotlightMetaDataStackView initCommon];
-[FI_TSpotlightMetaDataStackView awakeFromNib];
-[FI_TSpotlightMetaDataStackView aboutToTearDown];
-[FI_TSpotlightMetaDataStackView spotlightMetaData];
-[FI_TSpotlightMetaDataStackView setSpotlightMetaData:];
-[FI_TSpotlightMetaDataStackView metaDataOrder];
-[FI_TSpotlightMetaDataStackView setMetaDataOrder:];
-[FI_TSpotlightMetaDataStackView filteredMetadata];
-[FI_TSpotlightMetaDataStackView setFilteredMetadata:];
-[FI_TSpotlightMetaDataStackView setInterRowGap:];
-[FI_TSpotlightMetaDataStackView viewForTitleWidth];
-[FI_TSpotlightMetaDataStackView setViewForTitleWidth:];
-[FI_TSpotlightMetaDataStackView numRows];
-[FI_TSpotlightMetaDataStackView stackView];
-[FI_TSpotlightMetaDataStackView prepareForAnimatingExpansion:];
-[FI_TSpotlightMetaDataStackView populate];
-[FI_TSpotlightMetaDataStackView reset];
-[FI_TSpotlightMetaDataStackView hiddenAttributesCountDelta];
-[FI_TSpotlightMetaDataStackView isFilterActive];
-[FI_TSpotlightMetaDataStackView setFilterActive:];
-[FI_TSpotlightMetaDataStackView interRowGap];
-[FI_TSpotlightMetaDataStackView maxAttributesToDisplay];
-[FI_TSpotlightMetaDataStackView setMaxAttributesToDisplay:];
-[FI_TSpotlightMetaDataStackView addLabelSuffix];
-[FI_TSpotlightMetaDataStackView setAddLabelSuffix:];
-[FI_TSpotlightMetaDataStackView showAttributesWithNoData];
-[FI_TSpotlightMetaDataStackView setShowAttributesWithNoData:];
-[FI_TSpotlightMetaDataStackView useRelativeDates];
-[FI_TSpotlightMetaDataStackView setUseRelativeDates:];
-[FI_TSpotlightMetaDataStackView centerAligned];

@end

@interface FI_TStandardViewSettings : NSObject {
    /* instance variables */
    {TNSRef<NSMutableDictionary, void>="fRef"@"NSMutableDictionary"} _settings;
    {TNSRef<FI_TIconViewSettings, void>="fRef"@"FI_TIconViewSettings"} _iconViewSettings;
    {TNSRef<FI_TListViewSettings, void>="fRef"@"FI_TListViewSettings"} _listViewSettings;
}

@property (T@"FI_TIconViewSettings",&,D,N) iconViewSettings;
@property (T@"FI_TListViewSettings",&,D,N) listViewSettings;

/* class methods */
+[FI_TStandardViewSettings standardViewSettingsWithRegID:];
+[FI_TStandardViewSettings standardViewSettings];
+[FI_TStandardViewSettings standardSearchViewSettings];
+[FI_TStandardViewSettings saveStandardViewSettingsForNewUser];
+[FI_TStandardViewSettings listViewSettingsFromDefaults];
+[FI_TStandardViewSettings iconViewSettingsFromDefaultsForNode:];
+[FI_TStandardViewSettings finalize];

/* instance methods */
-[FI_TStandardViewSettings initForRegID:];
-[FI_TStandardViewSettings save];
-[FI_TStandardViewSettings iconViewSettings];
-[FI_TStandardViewSettings setIconViewSettings:];
-[FI_TStandardViewSettings listViewSettings];
-[FI_TStandardViewSettings setListViewSettings:];

@end

@interface FI_TStdAlertSheetController : NSObject {
    /* instance variables */
    {TNSRef<NSObject<TStdAlertSheetClientProtocol>, void>="fRef"@"NSObject<TStdAlertSheetClientProtocol>"} _client;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _notifySuppression;
    @"FI_TStdAlertSheetController" _selfReference;
}

@property (T@"FI_TStdAlertSheetController",&,N,V_selfReference) selfReference;

/* class methods */
+[FI_TStdAlertSheetController stdAlertSheetWithClient:parentWindow:mainText:subText:okStr:cancelStr:otherStr:alertStyle:defaultButton:showSuppressionButton:suppressionButtonTitle:notifySuppression:];

/* instance methods */
-[FI_TStdAlertSheetController alertDidEnd:returnCode:contextInfo:];
-[FI_TStdAlertSheetController selfReference];
-[FI_TStdAlertSheetController setSelfReference:];

@end

@interface FI_TSubviewSorter : NSObject {
    /* instance variables */
    {function<NSComparisonResult (__kindof NSView *, __kindof NSView *)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<NSComparisonResult (__kindof NSView *, __kindof NSView *)>}} _sortComparator;
}

@property (T{function<NSComparisonResult (__kindof NSView *, __kindof NSView *)>={type=[32C]}^{__base<NSComparisonResult (__kindof NSView *, __kindof NSView *)>}},V_sortComparator) sortComparator;

/* instance methods */
-[FI_TSubviewSorter sortSubviewsForView:];
-[FI_TSubviewSorter sortComparator];
-[FI_TSubviewSorter setSortComparator:];

@end

@interface FI_TTableHeaderView : NSTableHeaderView

/* instance methods */
-[FI_TTableHeaderView _drawHeaderDragImageForColumn:];
-[FI_TTableHeaderView headerRectOfColumn:];

@end

@interface FI_TTableView : NSTableView {
    /* instance variables */
    c _acceptsFirstMouse;
}

@property (Tc,V_acceptsFirstMouse) acceptsFirstMouse;
@property (TB,D) autoforwardsScrollWheelEvents;
@property (TQ,D) controlSize;

/* instance methods */
-[FI_TTableView initWithFrame:];
-[FI_TTableView initWithCoder:];
-[FI_TTableView awakeFromNib];
-[FI_TTableView initCommon];
-[FI_TTableView awakeCommon];
-[FI_TTableView acceptsFirstMouse:];
-[FI_TTableView autoforwardsScrollWheelEvents];
-[FI_TTableView setAutoforwardsScrollWheelEvents:];
-[FI_TTableView controlSize];
-[FI_TTableView setControlSize:];
-[FI_TTableView addTableColumn:];
-[FI_TTableView _windowChangedKeyState];
-[FI_TTableView drawRect:];
-[FI_TTableView viewWillMoveToWindow:];
-[FI_TTableView viewDidMoveToWindow];
-[FI_TTableView viewWillMoveToSuperview:];
-[FI_TTableView viewDidMoveToSuperview];
-[FI_TTableView acceptsFirstMouse];
-[FI_TTableView setAcceptsFirstMouse:];

@end

@interface FI_TTableViewButtonCell : FI_TButtonCell

/* instance methods */
-[FI_TTableViewButtonCell hitTestForEvent:inRect:ofView:];

@end

@interface FI_TTableViewController : FI_IBaseTableViewController <NSTableViewDelegate>

@property (T@"FI_TTableViewDataSource",R,&,D) dataSource;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TTableViewController viewLoaded];
-[FI_TTableViewController dealloc];
-[FI_TTableViewController dataSourceClass];
-[FI_TTableViewController dataSource];
-[FI_TTableViewController tableView];
-[FI_TTableViewController tableViewNoLoad];
-[FI_TTableViewController setView:];
-[FI_TTableViewController tableView:selectionIndexesForProposedSelection:];

@end

@interface FI_TTableViewDataSource : NSArrayController <NSTableViewDataSource> {
    /* instance variables */
    {TNSWeakPtr<FI_TTableView, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakTableView;
    {vector<TKeyValueBinder, std::__1::allocator<TKeyValueBinder> >="__begin_"^{TKeyValueBinder}"__end_"^{TKeyValueBinder}"__end_cap_"{__compressed_pair<TKeyValueBinder *, std::__1::allocator<TKeyValueBinder> >="__value_"^{TKeyValueBinder}}} _keyValueBinders;
}

@property (T@"FI_TTableView",W,D,N) tableView;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TTableViewDataSource initWithContent:];
-[FI_TTableViewDataSource initWithCoder:];
-[FI_TTableViewDataSource awakeFromNib];
-[FI_TTableViewDataSource initCommon];
-[FI_TTableViewDataSource awakeCommon];
-[FI_TTableViewDataSource dealloc];
-[FI_TTableViewDataSource tableView];
-[FI_TTableViewDataSource setTableView:];
-[FI_TTableViewDataSource bindToTableColumn:];
-[FI_TTableViewDataSource unbindFromTableColumn:];
-[FI_TTableViewDataSource replaceObject:withObject:];
-[FI_TTableViewDataSource replaceObjects:withObjects:];
-[FI_TTableViewDataSource clear];
-[FI_TTableViewDataSource tableView:validateDrop:proposedRow:proposedDropOperation:];
-[FI_TTableViewDataSource tableView:acceptDrop:row:dropOperation:];

@end

@interface FI_TTableViewItem : NSObject <NSCopying> {
    /* instance variables */
    {TNSRef<NSMutableDictionary, void>="fRef"@"NSMutableDictionary"} _data;
}

@property (T@"NSDictionary",R,&,D,N) data;

/* class methods */
+[FI_TTableViewItem keyPathForKey:];

/* instance methods */
-[FI_TTableViewItem init];
-[FI_TTableViewItem copyWithZone:];
-[FI_TTableViewItem data];
-[FI_TTableViewItem objectForKey:];
-[FI_TTableViewItem setObject:forKey:];
-[FI_TTableViewItem removeObjectForKey:];

@end

@interface FI_TTableViewShrinkToFitController : FI_TShrinkToFitController {
    /* instance variables */
    Q _row;
    Q _column;
}

@property (TQ,V_row) row;
@property (TQ,V_column) column;

/* instance methods */
-[FI_TTableViewShrinkToFitController init];
-[FI_TTableViewShrinkToFitController initWithParentWindow:renameOp:delegate:row:column:];
-[FI_TTableViewShrinkToFitController catchUpWithDataSourceChanges:];
-[FI_TTableViewShrinkToFitController row];
-[FI_TTableViewShrinkToFitController setRow:];
-[FI_TTableViewShrinkToFitController column];
-[FI_TTableViewShrinkToFitController setColumn:];

@end

@interface FI_TTagCircleImageView : FI_TImageView {
    /* instance variables */
    {TNSRef<NSNumber, void>="fRef"@"NSNumber"} _colorNumber;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _colorNumberBinder;
}

@property (T@"NSNumber",D,N) colorNumber;

/* instance methods */
-[FI_TTagCircleImageView awakeFromNib];
-[FI_TTagCircleImageView dealloc];
-[FI_TTagCircleImageView viewWillMoveToSuperview:];
-[FI_TTagCircleImageView setColorNumber:];
-[FI_TTagCircleImageView colorNumber];
-[FI_TTagCircleImageView backgroundStyle];
-[FI_TTagCircleImageView setBackgroundStyle:];
-[FI_TTagCircleImageView updateImage];
-[FI_TTagCircleImageView accessibilityIsIgnored];

@end

@interface FI_TTagColumnRowView : NSTableRowView {
    /* instance variables */
    {TNSWeakPtr<FI_TTagColumnTableViewController, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakTableViewController;
}

@property (T@"FI_TTagColumnTableViewController",W,D,N) tableViewController;

/* instance methods */
-[FI_TTagColumnRowView tableViewController];
-[FI_TTagColumnRowView setTableViewController:];
-[FI_TTagColumnRowView setSelected:];

@end

@interface FI_TTagColumnTableView : FI_TTableView {
    /* instance variables */
    {TNSRef<FI_TTableViewShrinkToFitController, void>="fRef"@"FI_TTableViewShrinkToFitController"} _stfController;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _clipViewBoundsDidChangeObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _delegateTornDownObserver;
}

@property (T@"NSObject<TTagColumnTableViewDelegate>",W) delegate;

/* instance methods */
-[FI_TTagColumnTableView initWithCoder:];
-[FI_TTagColumnTableView awakeCommon];
-[FI_TTagColumnTableView aboutToTearDown];
-[FI_TTagColumnTableView delegate];
-[FI_TTagColumnTableView setDelegate:];
-[FI_TTagColumnTableView canDragRowsWithIndexes:atPoint:];
-[FI_TTagColumnTableView menuForEvent:];
-[FI_TTagColumnTableView stfEditorController];
-[FI_TTagColumnTableView preparedCellAtColumn:row:];
-[FI_TTagColumnTableView keyDown:];

@end

@interface FI_TTagColumnTableViewController : FI_TTableViewController <NSMenuDelegate, TMarkTornDown> {
    /* instance variables */
    {TNSWeakPtr<NSObject<TTagColumnTableViewControllerDelegate>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _selectedNode;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _clickedNodeForMenuEvent;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _editedNode;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _selectedObjectsObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _contentInsetsDidChangeObserver;
    {TNSRef<FI_TContainerLayoutManager, void>="fRef"@"FI_TContainerLayoutManager"} _containerLayoutManager;
    B tornDown;
}

@property (T@"FI_TContainerLayoutManager",&,N) containerLayoutManager;
@property (T{TFENode=^{OpaqueNodeRef}},N,V_editedNode) editedNode;
@property (T{TFENode=^{OpaqueNodeRef}},N,V_selectedNode) selectedNode;
@property (T@"NSObject<TTagColumnTableViewControllerDelegate>",W,D,N) delegate;
@property (TB,GisTornDown,VtornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TTagColumnTableViewController initWithDelegate:containerLayoutManager:];
-[FI_TTagColumnTableViewController viewLoaded];
-[FI_TTagColumnTableViewController dealloc];
-[FI_TTagColumnTableViewController aboutToTearDown];
-[FI_TTagColumnTableViewController delegate];
-[FI_TTagColumnTableViewController setDelegate:];
-[FI_TTagColumnTableViewController nibName];
-[FI_TTagColumnTableViewController updateSubviewContentInsets:];
-[FI_TTagColumnTableViewController dataSourceClass];
-[FI_TTagColumnTableViewController tagColumnDataSource];
-[FI_TTagColumnTableViewController containerLayoutManager];
-[FI_TTagColumnTableViewController setContainerLayoutManager:];
-[FI_TTagColumnTableViewController tableView:viewForTableColumn:row:];
-[FI_TTagColumnTableViewController tableView:didAddRowView:forRow:];
-[FI_TTagColumnTableViewController tableView:didRemoveRowView:forRow:];
-[FI_TTagColumnTableViewController selectedObjectsChanged];
-[FI_TTagColumnTableViewController indexOfTagNode:];
-[FI_TTagColumnTableViewController selectTag:];
-[FI_TTagColumnTableViewController selectTagWithName:];
-[FI_TTagColumnTableViewController tableView:heightOfRow:];
-[FI_TTagColumnTableViewController aboutToShowContextMenu:];
-[FI_TTagColumnTableViewController menuNeedsUpdate:];
-[FI_TTagColumnTableViewController validateMenuItem:];
-[FI_TTagColumnTableViewController rowForNode:];
-[FI_TTagColumnTableViewController editedNode];
-[FI_TTagColumnTableViewController setEditedNode:];
-[FI_TTagColumnTableViewController selectedNode];
-[FI_TTagColumnTableViewController setSelectedNode:];
-[FI_TTagColumnTableViewController isTornDown];
-[FI_TTagColumnTableViewController setTornDown:];

@end

@interface FI_TTagColumnTableViewDataSource : FI_TTableViewDataSource <TCoalescingNodeObserverProtocol> {
    /* instance variables */
    {shared_ptr<TCoalescingNodeObserverCocoaBridge>="__ptr_"^{TCoalescingNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _nodeObserver;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _tagsContainerNode;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TTagColumnTableViewDataSource awakeCommon];
-[FI_TTagColumnTableViewDataSource aboutToTearDown];
-[FI_TTagColumnTableViewDataSource prepareContent];
-[FI_TTagColumnTableViewDataSource refresh];
-[FI_TTagColumnTableViewDataSource coalescingNodeObserver:nodesAdded:toObservedNode:];
-[FI_TTagColumnTableViewDataSource coalescingNodeObserver:nodesChanged:inObservedNode:];
-[FI_TTagColumnTableViewDataSource coalescingNodeObserver:nodesDeleted:fromObservedNode:];
-[FI_TTagColumnTableViewDataSource coalescingNodeObserver:openSyncCompleted:];
-[FI_TTagColumnTableViewDataSource coalescingNodeObserver:openChildListUpdated:];
-[FI_TTagColumnTableViewDataSource tableViewItemAtIndex:];
-[FI_TTagColumnTableViewDataSource nodeAtIndex:];
-[FI_TTagColumnTableViewDataSource tableView:pasteboardWriterForRow:];
-[FI_TTagColumnTableViewDataSource tableView:validateDrop:proposedRow:proposedDropOperation:];
-[FI_TTagColumnTableViewDataSource tableView:acceptDrop:row:dropOperation:];

@end

@interface FI_TTagColumnTableViewItem : FI_TTableViewItem {
    /* instance variables */
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _node;
    B _drawSelected;
}

@property (T@"NSImage",R,&,D,N) image;
@property (T@"NSString",R,&,D,N) name;
@property (TB,N,V_drawSelected) drawSelected;

/* class methods */
+[FI_TTagColumnTableViewItem keyPathsForValuesAffectingImage];

/* instance methods */
-[FI_TTagColumnTableViewItem initWithTagNode:];
-[FI_TTagColumnTableViewItem node];
-[FI_TTagColumnTableViewItem setDrawSelected:];
-[FI_TTagColumnTableViewItem copyWithZone:];
-[FI_TTagColumnTableViewItem isEqual:];
-[FI_TTagColumnTableViewItem name];
-[FI_TTagColumnTableViewItem image];
-[FI_TTagColumnTableViewItem drawSelected];

@end

@interface FI_TTagEditorController : FI_TViewController <TCoalescingNodeObserverProtocol> {
    /* instance variables */
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _nodes;
    {shared_ptr<TCoalescingNodeObserverCocoaBridge>="__ptr_"^{TCoalescingNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _nodeObserver;
    {TNSRef<NSArray, void>="fRef"@"NSArray"} _originalTagAttributes;
    B _canceled;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _tagRegistryChangedObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _didEndEditingObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _forceTokenFieldToCommitObserver;
}

@property (TB,GisCanceled,V_canceled) canceled;
@property (T@"NSArray",C,D,N) tags;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TTagEditorController nibName];
-[FI_TTagEditorController viewLoaded];
-[FI_TTagEditorController dealloc];
-[FI_TTagEditorController taggingTokenField];
-[FI_TTagEditorController taggingTokenFieldNoLoad];
-[FI_TTagEditorController nodes];
-[FI_TTagEditorController setNodes:];
-[FI_TTagEditorController tags];
-[FI_TTagEditorController setTags:];
-[FI_TTagEditorController coalescingNodeObserver:nodesChanged:inObservedNode:];
-[FI_TTagEditorController applyTagsToNodes];
-[FI_TTagEditorController isCanceled];
-[FI_TTagEditorController setCanceled:];

@end

@interface FI_TTagInfo : NSObject {
    /* instance variables */
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _tagNode;
    @"NSString" _displayName;
    B _visibleInSidebar;
    B _pinnedInSidebar;
    q _labelColor;
    Q _numberOfItemsLackingThisTag;
}

@property (T@"NSString",&,N,V_displayName) displayName;
@property (TB,N,V_visibleInSidebar) visibleInSidebar;
@property (TB,R,N,V_pinnedInSidebar) pinnedInSidebar;
@property (Tq,R,N) sidebarIndex;
@property (Tq,N,V_labelColor) labelColor;
@property (TB,R,D,N) isDiscovered;
@property (TQ,N,V_numberOfItemsLackingThisTag) numberOfItemsLackingThisTag;

/* class methods */
+[FI_TTagInfo tagInfoWithName:];
+[FI_TTagInfo tagInfoWithDiscoveredName:];
+[FI_TTagInfo tagInfoWithName:tagNode:];
+[FI_TTagInfo labelColorForNewTag];
+[FI_TTagInfo setLabelColorForNewTag:];
+[FI_TTagInfo tagInfoWithName:tagNode:labelIndex:];
+[FI_TTagInfo tagsFromTagAttr:];
+[FI_TTagInfo tagsFromNames:];
+[FI_TTagInfo attrsFromTags:];
+[FI_TTagInfo labelFromTagData:];
+[FI_TTagInfo labelForTag:];
+[FI_TTagInfo labelForTags:];
+[FI_TTagInfo tagAttributes:withLabel:];
+[FI_TTagInfo tagAttributes:withLabel:visible:numItemsLackingTag:];
+[FI_TTagInfo tagAttributes:withLabel:visible:];
+[FI_TTagInfo tagAttributes:withLabel:visible:pinned:];
+[FI_TTagInfo tagFromTagAttributes:];
+[FI_TTagInfo tagsForTagsAndLabelIndex:labelIndex:];
+[FI_TTagInfo tagAttributesForNodes:];

/* instance methods */
-[FI_TTagInfo tagAttributes];
-[FI_TTagInfo syncFromTag:];
-[FI_TTagInfo initWithName:];
-[FI_TTagInfo initWithName:tagNode:label:isVisible:];
-[FI_TTagInfo dealloc];
-[FI_TTagInfo hash];
-[FI_TTagInfo isEqual:];
-[FI_TTagInfo isDiscovered];
-[FI_TTagInfo sidebarIndex];
-[FI_TTagInfo tagNode];
-[FI_TTagInfo labelColor];
-[FI_TTagInfo info];
-[FI_TTagInfo displayName];
-[FI_TTagInfo setDisplayName:];
-[FI_TTagInfo visibleInSidebar];
-[FI_TTagInfo setVisibleInSidebar:];
-[FI_TTagInfo pinnedInSidebar];
-[FI_TTagInfo setLabelColor:];
-[FI_TTagInfo numberOfItemsLackingThisTag];
-[FI_TTagInfo setNumberOfItemsLackingThisTag:];

@end

@interface FI_TTagInfoRegistry : NSObject <TCoalescingNodeObserverProtocol> {
    /* instance variables */
    {TNSRef<NSMutableDictionary, void>="fRef"@"NSMutableDictionary"} _registry;
    {shared_ptr<TCoalescingNodeObserverCocoaBridge>="__ptr_"^{TCoalescingNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _nodeObserver;
    {TReadWriteLock="fRWLock"{_opaque_pthread_rwlock_t="__sig"q"__opaque"[192c]}} _lock;
    i _discoveringTags;
    {TFENode="fNodeRef"^{OpaqueNodeRef}} _tagsContainerNode;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _favoriteTagsPrefChangedObserver;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TTagInfoRegistry copyTagInfoRegistry];
+[FI_TTagInfoRegistry finalize];
+[FI_TTagInfoRegistry tagSet];
+[FI_TTagInfoRegistry tagInfoForName:];
+[FI_TTagInfoRegistry tagInfosForNames:];
+[FI_TTagInfoRegistry isTagKnown:];
+[FI_TTagInfoRegistry knownTags];
+[FI_TTagInfoRegistry allTags];
+[FI_TTagInfoRegistry favoriteTagNames];
+[FI_TTagInfoRegistry indexOfFavorite:];
+[FI_TTagInfoRegistry setFavoriteTagNames:];
+[FI_TTagInfoRegistry favoriteTags];
+[FI_TTagInfoRegistry setFavoriteTags:];
+[FI_TTagInfoRegistry tagInfoForFavoriteIndex:];
+[FI_TTagInfoRegistry renameTag:to:];
+[FI_TTagInfoRegistry deleteTag:];
+[FI_TTagInfoRegistry startDiscovery];
+[FI_TTagInfoRegistry stopDiscovery];

/* instance methods */
-[FI_TTagInfoRegistry _init];
-[FI_TTagInfoRegistry aboutToTearDown];
-[FI_TTagInfoRegistry tagInfoForName:];
-[FI_TTagInfoRegistry tagInfoForNameWhileLocked:];
-[FI_TTagInfoRegistry tagInfosForNames:];
-[FI_TTagInfoRegistry isTagKnown:];
-[FI_TTagInfoRegistry knownTags];
-[FI_TTagInfoRegistry allTags];
-[FI_TTagInfoRegistry favoriteTagNames];
-[FI_TTagInfoRegistry setFavoriteTagNames:];
-[FI_TTagInfoRegistry favoriteTags];
-[FI_TTagInfoRegistry setFavoriteTags:];
-[FI_TTagInfoRegistry favoriteTagsPrefChanged:];
-[FI_TTagInfoRegistry startDiscoveringTags];
-[FI_TTagInfoRegistry stopDiscoveringTags];
-[FI_TTagInfoRegistry _refresh];
-[FI_TTagInfoRegistry _addNode:];
-[FI_TTagInfoRegistry _renameNode:];
-[FI_TTagInfoRegistry postRegistryChange:];
-[FI_TTagInfoRegistry coalescingNodeObserver:openSyncCompleted:];
-[FI_TTagInfoRegistry coalescingNodeObserver:openChildListUpdated:];
-[FI_TTagInfoRegistry coalescingNodeObserver:nodesChanged:inObservedNode:];

@end

@interface FI_TTagOperation : FI_IAsyncNodeOperation {
    /* instance variables */
    {shared_ptr<TTagsTask>="__ptr_"^{TTagsTask}"__cntrl_"^{__shared_weak_count}} _task;
    {TNSRef<FI_TTagOperationDelegate, void>="fRef"@"FI_TTagOperationDelegate"} _opDelegate;
}

/* instance methods */
-[FI_TTagOperation initWithNodes:forTask:];
-[FI_TTagOperation authorizationPrompt];
-[FI_TTagOperation configureOperationRecord:forIndex:];
-[FI_TTagOperation startSubOperation:];
-[FI_TTagOperation cancelOperation];
-[FI_TTagOperation runOperation];

@end

@interface FI_TTagOperationDelegate : NSObject <IAsyncNodeOperationDelegateProtocol> {
    /* instance variables */
    {mutex="__m_"{_opaque_pthread_mutex_t="__sig"q"__opaque"[56c]}} fLock;
    {TConditionVariable="fCondition"{condition_variable_any="__cv_"{condition_variable="__cv_"{_opaque_pthread_cond_t="__sig"q"__opaque"[40c]}}"__mut_"{shared_ptr<std::__1::mutex>="__ptr_"^{mutex}"__cntrl_"^{__shared_weak_count}}}"fWaitCount"i} fCondition;
    B tornDown;
}

@property (TB,GisTornDown,VtornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TTagOperationDelegate asyncNodeOperation:completedNotification:];
-[FI_TTagOperationDelegate waitForOperationToFinish];
-[FI_TTagOperationDelegate asyncNodeOperation:statusNotification:];
-[FI_TTagOperationDelegate asyncNodeOperation:errorNotification:error:reply:];
-[FI_TTagOperationDelegate aboutToTearDown];
-[FI_TTagOperationDelegate isTornDown];
-[FI_TTagOperationDelegate setTornDown:];

@end

@interface FI_TTagSuggestionsWindow : NSWindow {
    /* instance variables */
    @ _accessibilityParent;
}

@property (T@,&,V_accessibilityParent) accessibilityParent;

/* instance methods */
-[FI_TTagSuggestionsWindow dealloc];
-[FI_TTagSuggestionsWindow accessibilityIsIgnored];
-[FI_TTagSuggestionsWindow accessibilityAttributeValue:];
-[FI_TTagSuggestionsWindow worksWhenModal];
-[FI_TTagSuggestionsWindow accessibilityParent];
-[FI_TTagSuggestionsWindow setAccessibilityParent:];

@end

@interface FI_TTagSuggestionsWindowController : NSWindowController <NSWindowDelegate> {
    /* instance variables */
    {TNSWeakPtr<FI_TTaggingTokenField, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakTaggingTokenField;
    {CGRect="origin"{CGPoint="x"d"y"d}"size"{CGSize="width"d"height"d}} _tokenFieldFrameInWindowCache;
    {TRef<__CFMachPort *, TRetainReleasePolicy<CFMachPortRef> >="fRef"^{__CFMachPort}} _localEventMonitor;
    {TRef<__CFRunLoopSource *, TRetainReleasePolicy<CFRunLoopSourceRef> >="fRef"^{__CFRunLoopSource}} _localEventSource;
    B _hideSuggestionsWindowOnMouseUp;
    B _isShowingSuggestionsWindow;
    {TNSRef<NSLayoutConstraint, void>="fRef"@"NSLayoutConstraint"} _widthConstraint;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _tfWillMoveToWindowObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _tfDidMoveToWindowObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _tfFrameDidChangeObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _tfSuperScrollViewDidScrollObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _tfWindowWillCloseObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _tfWindowDidResizeObserver;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _taggingTokenFieldTornDownObserver;
}

@property (T@"FI_TTaggingTokenField",R,W,D,N) taggingTokenField;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TTagSuggestionsWindowController initWithSuggestionsViewController:taggingTokenField:];
-[FI_TTagSuggestionsWindowController dealloc];
-[FI_TTagSuggestionsWindowController taggingTokenField];
-[FI_TTagSuggestionsWindowController setTaggingTokenField:];
-[FI_TTagSuggestionsWindowController superScrollView];
-[FI_TTagSuggestionsWindowController startObservingTokenFieldWindow:];
-[FI_TTagSuggestionsWindowController stopObservingTokenFieldWindow];
-[FI_TTagSuggestionsWindowController tokenFieldWillMoveToWindow:];
-[FI_TTagSuggestionsWindowController tokenFieldDidMoveToWindow];
-[FI_TTagSuggestionsWindowController tokenFieldFrameMayHaveChanged];
-[FI_TTagSuggestionsWindowController tokenFieldWindowWillClose];
-[FI_TTagSuggestionsWindowController tokenFieldWindowFrameChanged:];
-[FI_TTagSuggestionsWindowController superScrollViewDidScroll];
-[FI_TTagSuggestionsWindowController windowWillClose:];
-[FI_TTagSuggestionsWindowController updateWindowFrame];
-[FI_TTagSuggestionsWindowController hideSuggestionsWindowWithCommit:];
-[FI_TTagSuggestionsWindowController showSuggestionsWindow];
-[FI_TTagSuggestionsWindowController _postAccessibilityTaggingWindowCreatedNotification];

@end

@interface FI_TTagTextField : FI_TTextField

@property (T@"NSObject<TTagTextFieldDelegate>",W,D) delegate;

/* instance methods */
-[FI_TTagTextField becomeFirstResponder];
-[FI_TTagTextField acceptsFirstResponder];

@end

@interface FI_TTagTokenAttachmentCell : NSTokenAttachmentCell {
    /* instance variables */
    B _titleShowsSelectedColorCircle;
    B _dottedOutline;
    q _labelColor;
    Q _numberOfItemsLackingThisTag;
}

/* class methods */
+[FI_TTagTokenAttachmentCell transferFromTokenAttachmentCell:];

/* instance methods */
-[FI_TTagTokenAttachmentCell init];
-[FI_TTagTokenAttachmentCell selected];
-[FI_TTagTokenAttachmentCell setTitle:];
-[FI_TTagTokenAttachmentCell updateAttributedStringValueForState];
-[FI_TTagTokenAttachmentCell tagExists];
-[FI_TTagTokenAttachmentCell mixedState];
-[FI_TTagTokenAttachmentCell tokenFillColor];
-[FI_TTagTokenAttachmentCell tokenOutlineColor];
-[FI_TTagTokenAttachmentCell cellSizeForBounds:];
-[FI_TTagTokenAttachmentCell drawingRectForBounds:];
-[FI_TTagTokenAttachmentCell titleRectForBounds:];
-[FI_TTagTokenAttachmentCell drawWithFrame:inView:];
-[FI_TTagTokenAttachmentCell drawTokenWithFrame:inView:];

@end

@interface FI_TTaggingPopoverContentViewController : FI_TViewController {
    /* instance variables */
    @"FI_TTextField" _titleField;
    @"FI_TTagEditorController" _tagEditorController;
    {TNSWeakPtr<FI_TTaggingTokenField, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakTokenField;
    @"FI_TUpdateLayerView" _suggestionsTableViewWrapper;
}

@property (T@"FI_TTaggingTokenField",R,W,D) tokenField;

/* instance methods */
-[FI_TTaggingPopoverContentViewController viewLoaded];
-[FI_TTaggingPopoverContentViewController nibName];
-[FI_TTaggingPopoverContentViewController tokenField];
-[FI_TTaggingPopoverContentViewController setTokenField:];
-[FI_TTaggingPopoverContentViewController setNodes:];
-[FI_TTaggingPopoverContentViewController cancelOperation:];

@end

@interface FI_TTaggingPopoverController : FI_TPopoverController {
    /* instance variables */
    {TNSRef<FI_TTaggingPopoverContentViewController, void>="fRef"@"FI_TTaggingPopoverContentViewController"} _popoverContentViewController;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _didEndEditingObserver;
    {TNSRef<FI_TTagEditorController, void>="fRef"@"FI_TTagEditorController"} _editorController;
}

/* instance methods */
-[FI_TTaggingPopoverController initWithWidth:];
-[FI_TTaggingPopoverController aboutToTearDown];
-[FI_TTaggingPopoverController setNodes:];
-[FI_TTaggingPopoverController showPopoverOverNode:forNodes:belowView:];
-[FI_TTaggingPopoverController showPopoverForNodes:belowView:verticalInset:];
-[FI_TTaggingPopoverController popoverDidShow:];
-[FI_TTaggingPopoverController popoverWillClose:];
-[FI_TTaggingPopoverController cancel:];

@end

@interface FI_TTaggingSuggestionsTableViewDataSource : FI_TTableViewDataSource

@end

@interface FI_TTaggingSuggestionsTableViewItem : FI_TTableViewItem {
    /* instance variables */
    q _labelColor;
    B _userVisible;
    B _pinned;
    q _sidebarIndex;
    B _isShowAll;
    B _isCreateTag;
    B _needsCustomSelect;
    B _isMoveTag;
    @"NSString" _tagName;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _labelColorBinder;
    @"FI_TLabelView" labelColorView;
}

@property (T@"NSImage",&,D,N) image;
@property (T@"NSString",&,D,N) name;
@property (Tq,R,N,V_labelColor) labelColor;
@property (TB,R,N,V_userVisible) userVisible;
@property (TB,R,N,V_pinned) pinned;
@property (Tq,R,N,V_sidebarIndex) sidebarIndex;
@property (TB,R,N,V_isShowAll) isShowAll;
@property (TB,R,D,N) isTag;
@property (TB,R,N,V_isCreateTag) isCreateTag;
@property (TB,R,N,V_isMoveTag) isMoveTag;
@property (TB,R,N,V_needsCustomSelect) needsCustomSelect;
@property (T@"NSString",C,N,V_tagName) tagName;
@property (T@"FI_TLabelView",W,N,VlabelColorView) labelColorView;

/* class methods */
+[FI_TTaggingSuggestionsTableViewItem itemForTag:needsCustomSelect:];
+[FI_TTaggingSuggestionsTableViewItem showAllItem];
+[FI_TTaggingSuggestionsTableViewItem itemForCreateNewTag:labelColorView:];
+[FI_TTaggingSuggestionsTableViewItem itemForMoveTag:];

/* instance methods */
-[FI_TTaggingSuggestionsTableViewItem setLabelColor:];
-[FI_TTaggingSuggestionsTableViewItem initWithTag:needsCustomSelect:];
-[FI_TTaggingSuggestionsTableViewItem copyWithZone:];
-[FI_TTaggingSuggestionsTableViewItem dealloc];
-[FI_TTaggingSuggestionsTableViewItem name];
-[FI_TTaggingSuggestionsTableViewItem setName:];
-[FI_TTaggingSuggestionsTableViewItem colorNumber];
-[FI_TTaggingSuggestionsTableViewItem setColorNumber:];
-[FI_TTaggingSuggestionsTableViewItem isTag];
-[FI_TTaggingSuggestionsTableViewItem labelColor];
-[FI_TTaggingSuggestionsTableViewItem userVisible];
-[FI_TTaggingSuggestionsTableViewItem pinned];
-[FI_TTaggingSuggestionsTableViewItem sidebarIndex];
-[FI_TTaggingSuggestionsTableViewItem isShowAll];
-[FI_TTaggingSuggestionsTableViewItem isCreateTag];
-[FI_TTaggingSuggestionsTableViewItem isMoveTag];
-[FI_TTaggingSuggestionsTableViewItem needsCustomSelect];
-[FI_TTaggingSuggestionsTableViewItem tagName];
-[FI_TTaggingSuggestionsTableViewItem setTagName:];
-[FI_TTaggingSuggestionsTableViewItem labelColorView];
-[FI_TTaggingSuggestionsTableViewItem setLabelColorView:];

@end

@interface FI_TTaggingSuggestionsViewController : FI_TViewController {
    /* instance variables */
    {TNSRef<FI_TTableView, void>="fRef"@"FI_TTableView"} _tableView;
    {TNSRef<FI_TLabelView, void>="fRef"@"FI_TLabelView"} _labelColorView;
    {TNSWeakPtr<FI_TTaggingTokenField, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakTokenField;
    B _showLabelColorView;
    B _showingAll;
    B _needShowAll;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _previousTypedPartOfMatchingName;
    B _fadeScrolledRows;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _topClipViewMaskImage;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _bottomClipViewMaskImage;
    {TNSRef<NSImage, void>="fRef"@"NSImage"} _topAndBottomClipViewMaskImage;
    d _lastIndexSelected;
    d _lastScrollOffset;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _tagRegistryChangedObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _generateNewTagCompletionsObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _suggestionsWillShowObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _clipViewFrameChangedObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _clipViewBoundsChangedObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _showAllIsSelectedObserver;
    {TNSRef<NSLayoutConstraint, void>="fRef"@"NSLayoutConstraint"} _maxHeightConstraint;
}

@property (TB,V_fadeScrolledRows) fadeScrolledRows;
@property (T@"FI_TTableView",&,D,N) tableView;
@property (T@"FI_TLabelView",&,D,N) labelColorView;
@property (TB,N,V_showLabelColorView) showLabelColorView;
@property (T@"FI_TTaggingTokenField",W,N) taggingTokenField;

/* instance methods */
-[FI_TTaggingSuggestionsViewController viewLoaded];
-[FI_TTaggingSuggestionsViewController stackView];
-[FI_TTaggingSuggestionsViewController tableView];
-[FI_TTaggingSuggestionsViewController setTableView:];
-[FI_TTaggingSuggestionsViewController labelColorView];
-[FI_TTaggingSuggestionsViewController setLabelColorView:];
-[FI_TTaggingSuggestionsViewController tableViewNoLoad];
-[FI_TTaggingSuggestionsViewController dataSource];
-[FI_TTaggingSuggestionsViewController nibName];
-[FI_TTaggingSuggestionsViewController suggestionsDataSource];
-[FI_TTaggingSuggestionsViewController aboutToTearDown];
-[FI_TTaggingSuggestionsViewController tearDownClipViewMask];
-[FI_TTaggingSuggestionsViewController taggingTokenField];
-[FI_TTaggingSuggestionsViewController setTaggingTokenField:];
-[FI_TTaggingSuggestionsViewController tableView:viewForTableColumn:row:];
-[FI_TTaggingSuggestionsViewController tableView:selectionIndexesForProposedSelection:];
-[FI_TTaggingSuggestionsViewController textView];
-[FI_TTaggingSuggestionsViewController singleClickAction:];
-[FI_TTaggingSuggestionsViewController generateNewTagCompletions:];
-[FI_TTaggingSuggestionsViewController generateNewTagCompletionsForString:];
-[FI_TTaggingSuggestionsViewController insertSuggestionAndSelectUntypedPortionForString:];
-[FI_TTaggingSuggestionsViewController sendArrowKeyToTable:];
-[FI_TTaggingSuggestionsViewController moveToPreviousOrNextSuggestion:];
-[FI_TTaggingSuggestionsViewController indexBeforeNontokenizedObject];
-[FI_TTaggingSuggestionsViewController tokenizedTagPriorToNonTokenized];
-[FI_TTaggingSuggestionsViewController indexOfNontokenizedObject];
-[FI_TTaggingSuggestionsViewController tokenizedTagsListedInField];
-[FI_TTaggingSuggestionsViewController sortBySidebarIndexDescriptor];
-[FI_TTaggingSuggestionsViewController sortByNameDescriptor];
-[FI_TTaggingSuggestionsViewController showAll:];
-[FI_TTaggingSuggestionsViewController showSuggestionsForString:];
-[FI_TTaggingSuggestionsViewController numberOfTopTagsToSuggest];
-[FI_TTaggingSuggestionsViewController numberOfRowsWhenShowingAll];
-[FI_TTaggingSuggestionsViewController calcMaxHeight];
-[FI_TTaggingSuggestionsViewController updateMaxHeightConstraint];
-[FI_TTaggingSuggestionsViewController doCustomSelectionIfNeeded];
-[FI_TTaggingSuggestionsViewController tableViewSelectionDidChange:];
-[FI_TTaggingSuggestionsViewController setShowLabelColorView:];
-[FI_TTaggingSuggestionsViewController labelColorChanged:];
-[FI_TTaggingSuggestionsViewController configureClipViewMask];
-[FI_TTaggingSuggestionsViewController clipViewBoundsOrFrameChanged];
-[FI_TTaggingSuggestionsViewController fadeScrolledRows];
-[FI_TTaggingSuggestionsViewController setFadeScrolledRows:];
-[FI_TTaggingSuggestionsViewController showLabelColorView];

@end

@interface FI_TTaggingSuggestionsViewRowView : NSTableRowView

/* instance methods */
-[FI_TTaggingSuggestionsViewRowView _semanticContext];
-[FI_TTaggingSuggestionsViewRowView isEmphasized];

@end

@interface FI_TTaggingTokenField : NSTokenField <TTouchBarTagsViewTagProviding, NSTouchBarDelegate, TMarkTornDown> {
    /* instance variables */
    {TNSRef<FI_TTaggingSuggestionsViewController, void>="fRef"@"FI_TTaggingSuggestionsViewController"} _suggestionsViewController;
    {TNSRef<FI_TTagSuggestionsWindowController, void>="fRef"@"FI_TTagSuggestionsWindowController"} _suggestionsWindowController;
    {CGSize="width"d"height"d} _minSize;
    {CGSize="width"d"height"d} _maxSize;
    B _isInPopover;
    B _becomingFirstResponder;
    B _autoResizesVertically;
    B _inhibitSuggestions;
    B _ignoreTextChanged;
    Q _completionLength;
    B _showSuggestionsTableInMenu;
    B _wasCancelled;
    {TNSWeakPtr<FI_TRunAfterHelper, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _showSuggestionsWindowToken;
    B _isFirstResponder;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _tfWindowFirstResponderObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _tfWindowDidBecomeKeyObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _tfWindowDidResignKeyObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _sWindowDidHideObserver;
    {TNSRef<NSTouchBar, void>="fRef"@"NSTouchBar"} _editTagsTouchBar;
    {TNSRef<NSCustomTouchBarItem, void>="fRef"@"NSCustomTouchBarItem"} _touchBarAddTagsToolBarItem;
    {TNSRef<NSSet<NSString *>, void>="fRef"@"NSSet"} _touchBarTagTokens;
    {vector<CGSize, std::__1::allocator<CGSize> >="__begin_"^{CGSize}"__end_"^{CGSize}"__end_cap_"{__compressed_pair<CGSize *, std::__1::allocator<CGSize> >="__value_"^{CGSize}}} _lastFourIntrinsicContentSizes;
    B tornDown;
}

@property (T@"NSArray",&,D,N) tagAttributes;
@property (TB,N,V_autoResizesVertically) autoResizesVertically;
@property (TB,N,V_showSuggestionsTableInMenu) showSuggestionsTableInMenu;
@property (TB,N,V_ignoreTextChanged) ignoreTextChanged;
@property (TB,N,V_inhibitSuggestions) inhibitSuggestions;
@property (TB,R,N,V_wasCancelled) wasCancelled;
@property (TQ,N,V_completionLength) completionLength;
@property (T{CGSize=dd},N,V_minSize) minSize;
@property (T{CGSize=dd},N,V_maxSize) maxSize;
@property (TB,N,GisInPopover,V_isInPopover) inPopover;
@property (TB,GisTornDown,VtornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TTaggingTokenField cellClass];

/* instance methods */
-[FI_TTaggingTokenField initWithCoder:];
-[FI_TTaggingTokenField initWithFrame:];
-[FI_TTaggingTokenField awakeFromNib];
-[FI_TTaggingTokenField initCommon];
-[FI_TTaggingTokenField setInPopover:];
-[FI_TTaggingTokenField awakeCommon];
-[FI_TTaggingTokenField aboutToTearDown];
-[FI_TTaggingTokenField doCommandBySelector:];
-[FI_TTaggingTokenField heightForRows:];
-[FI_TTaggingTokenField setMinSize:];
-[FI_TTaggingTokenField setMaxSize:];
-[FI_TTaggingTokenField setFrameSize:];
-[FI_TTaggingTokenField setBoundsSize:];
-[FI_TTaggingTokenField intrinsicContentSize];
-[FI_TTaggingTokenField setAutoResizesVertically:];
-[FI_TTaggingTokenField resizeVertically];
-[FI_TTaggingTokenField textDidChange:];
-[FI_TTaggingTokenField tagAttributes];
-[FI_TTaggingTokenField tagsAsAttributes];
-[FI_TTaggingTokenField tokenizedTagsAsAttributes];
-[FI_TTaggingTokenField postGenerateCompletionsNotification:];
-[FI_TTaggingTokenField postSuggestionsWillShowNotification];
-[FI_TTaggingTokenField setTagAttributes:];
-[FI_TTaggingTokenField suggestionsWindowIsVisible];
-[FI_TTaggingTokenField setShowSuggestionsTableInMenu:];
-[FI_TTaggingTokenField suggestionsViewController];
-[FI_TTaggingTokenField textView:menu:forEvent:atIndex:];
-[FI_TTaggingTokenField viewWillMoveToWindow:];
-[FI_TTaggingTokenField viewDidMoveToWindow];
-[FI_TTaggingTokenField viewWillMoveToSuperview:];
-[FI_TTaggingTokenField viewDidMoveToSuperview];
-[FI_TTaggingTokenField tokenFieldWindowBecameKey];
-[FI_TTaggingTokenField tokenFieldWindowResignedKey];
-[FI_TTaggingTokenField becomeFirstResponder];
-[FI_TTaggingTokenField _becomeFirstResponder];
-[FI_TTaggingTokenField _resignFirstResponder];
-[FI_TTaggingTokenField moveToEndOfText];
-[FI_TTaggingTokenField selectText:];
-[FI_TTaggingTokenField showSuggestionsWindow];
-[FI_TTaggingTokenField showSuggestionsWindowIfNeeded];
-[FI_TTaggingTokenField hideSuggestionsWindowWithCommit:];
-[FI_TTaggingTokenField closeSuggestionsWindow];
-[FI_TTaggingTokenField suggestionsWindowDidHideNotification:];
-[FI_TTaggingTokenField suggestionsListDidChange];
-[FI_TTaggingTokenField firstResponderChanged:];
-[FI_TTaggingTokenField accessibilityChildrenAttributeValue];
-[FI_TTaggingTokenField makeTouchBar];
-[FI_TTaggingTokenField touchBar:makeItemForIdentifier:];
-[FI_TTaggingTokenField touchBarAddTagsViewController];
-[FI_TTaggingTokenField autoResizesVertically];
-[FI_TTaggingTokenField showSuggestionsTableInMenu];
-[FI_TTaggingTokenField ignoreTextChanged];
-[FI_TTaggingTokenField setIgnoreTextChanged:];
-[FI_TTaggingTokenField inhibitSuggestions];
-[FI_TTaggingTokenField setInhibitSuggestions:];
-[FI_TTaggingTokenField wasCancelled];
-[FI_TTaggingTokenField completionLength];
-[FI_TTaggingTokenField setCompletionLength:];
-[FI_TTaggingTokenField minSize];
-[FI_TTaggingTokenField maxSize];
-[FI_TTaggingTokenField isInPopover];
-[FI_TTaggingTokenField isTornDown];
-[FI_TTaggingTokenField setTornDown:];

@end

@interface FI_TTaggingTokenFieldCell : NSTokenFieldCell {
    /* instance variables */
    {TNSRef<NSObject, void>="fRef"@"NSObject"} _objectValue;
}

/* instance methods */
-[FI_TTaggingTokenFieldCell copyWithZone:];
-[FI_TTaggingTokenFieldCell cellSizeForBounds:];
-[FI_TTaggingTokenFieldCell cellHeightForRows:];
-[FI_TTaggingTokenFieldCell setPlaceholderString:];
-[FI_TTaggingTokenFieldCell setObjectValue:];
-[FI_TTaggingTokenFieldCell accessibilityAttributeNames];
-[FI_TTaggingTokenFieldCell accessibilityAttributeValue:];
-[FI_TTaggingTokenFieldCell accessibilitySharedFocusAttributeValue];
-[FI_TTaggingTokenFieldCell accessibilityChildrenAttributeValue];

@end

@interface FI_TTaggingTokenFieldDelegate : NSObject <NSTokenFieldDelegate>

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TTaggingTokenFieldDelegate control:textView:doCommandBySelector:];
-[FI_TTaggingTokenFieldDelegate tokenField:completionsForSubstring:indexOfToken:indexOfSelectedItem:];
-[FI_TTaggingTokenFieldDelegate tokenField:setUpTokenAttachmentCell:forRepresentedObject:];
-[FI_TTaggingTokenFieldDelegate tokenField:editingStringForRepresentedObject:];
-[FI_TTaggingTokenFieldDelegate tokenField:representedObjectForEditingString:];
-[FI_TTaggingTokenFieldDelegate tokenFieldCell:shouldAddObjects:atIndex:];
-[FI_TTaggingTokenFieldDelegate tokenField:displayStringForRepresentedObject:];

@end

@interface FI_TTagsImageView : FI_TImageView {
    /* instance variables */
    B _dimmed;
    q _backgroundStyle;
    {vector<int, std::__1::allocator<int> >="__begin_"^i"__end_"^i"__end_cap_"{__compressed_pair<int *, std::__1::allocator<int> >="__value_"^i}} _tags;
    B _inBatchUpdate;
}

@property (Tq,N,V_backgroundStyle) backgroundStyle;
@property (TB,N,GisDimmed,V_dimmed) dimmed;
@property (TB,N,GisInBatchUpdate,V_inBatchUpdate) inBatchUpdate;

/* instance methods */
-[FI_TTagsImageView initCommon];
-[FI_TTagsImageView setBackgroundStyle:];
-[FI_TTagsImageView setDimmed:];
-[FI_TTagsImageView isSelected];
-[FI_TTagsImageView tags];
-[FI_TTagsImageView setTags:];
-[FI_TTagsImageView setInBatchUpdate:];
-[FI_TTagsImageView updateTagsImage];
-[FI_TTagsImageView backgroundStyle];
-[FI_TTagsImageView isInBatchUpdate];
-[FI_TTagsImageView isDimmed];

@end

@interface FI_TTargetActionFunctor : NSObject {
    /* instance variables */
    {unique_function<void ()>="fLambdaHolder"{unique_ptr<fstd::finder_callable_details::callable_holder_base<void>, std::__1::default_delete<fstd::finder_callable_details::callable_holder_base<void> > >="__ptr_"{__compressed_pair<fstd::finder_callable_details::callable_holder_base<void> *, std::__1::default_delete<fstd::finder_callable_details::callable_holder_base<void> > >="__value_"^{callable_holder_base<void>}}}} _functor;
}

/* class methods */
+[FI_TTargetActionFunctor targetActionGlue:withFunctor:];
+[FI_TTargetActionFunctor targetActionGlue:];

/* instance methods */
-[FI_TTargetActionFunctor bindTarget:];
-[FI_TTargetActionFunctor initWithFunctor:];
-[FI_TTargetActionFunctor action:];

@end

@interface FI_TTextCell : NSTextFieldCell {
    /* instance variables */
    {TNSRef<NSColor, void>="fRef"@"NSColor"} _enabledTextColor;
    {TNSRef<NSColor, void>="fRef"@"NSColor"} _disabledTextColor;
    B _drawGrayTextWhenDisabled;
    B _centerVertically;
}

@property (T@"NSColor",&,D,N) enabledTextColor;
@property (T@"NSColor",&,D,N) disabledTextColor;
@property (TB,N,V_drawGrayTextWhenDisabled) drawGrayTextWhenDisabled;
@property (TB,N,V_centerVertically) centerVertically;

/* instance methods */
-[FI_TTextCell initTextCell:];
-[FI_TTextCell initWithCoder:];
-[FI_TTextCell awakeFromNib];
-[FI_TTextCell initCommon];
-[FI_TTextCell awakeCommon];
-[FI_TTextCell copyWithZone:];
-[FI_TTextCell enabledTextColor];
-[FI_TTextCell setEnabledTextColor:];
-[FI_TTextCell disabledTextColor];
-[FI_TTextCell setDisabledTextColor:];
-[FI_TTextCell setEnabled:];
-[FI_TTextCell setDrawGrayTextWhenDisabled:];
-[FI_TTextCell setCenterVertically:];
-[FI_TTextCell titleRectForBounds:];
-[FI_TTextCell hitTestForEvent:inRect:ofView:];
-[FI_TTextCell drawGrayTextWhenDisabled];
-[FI_TTextCell centerVertically];

@end

@interface FI_TTextField : NSTextField <TBestFitStringSelectorDelegate> {
    /* instance variables */
    {CGSize="width"d"height"d} _maxSize;
    {CGSize="width"d"height"d} _minSize;
    {CGSize="width"d"height"d} _idealSize;
    B _idealSizeIsDirty;
    {TNSRef<NSColor, void>="fRef"@"NSColor"} _enabledTextColor;
    {TNSRef<NSColor, void>="fRef"@"NSColor"} _disabledTextColor;
    B _autoSizeToFit;
    B _autoAdjustHeightToFit;
    B _sizingInProgress;
    B _drawGrayTextWhenDisabled;
    B _delayWindowOrderingOnClickThrough;
    {TriStateBool="fState"i} _isEnabledCacheWhenNotKey;
    B _isInsideWindowChangedKeyState;
    B _stringSelectorUpdateTextWithAttributedString;
    {shared_ptr<FI_TBestFitStringSelector>="__ptr_"^{FI_TBestFitStringSelector}"__cntrl_"^{__shared_weak_count}} _bestFitStringSelector;
    {shared_ptr<TBestFitFormatterSelector>="__ptr_"^{TBestFitFormatterSelector}"__cntrl_"^{__shared_weak_count}} _bestFitFormatterSelector;
    B _disableIntegralFrames;
}

@property (TB,N,V_idealSizeIsDirty) idealSizeIsDirty;
@property (T{CGSize=dd},N,V_maxSize) maxSize;
@property (T{CGSize=dd},N,V_minSize) minSize;
@property (T{CGSize=dd},R,N,V_idealSize) idealSize;
@property (T@"NSColor",&,D,N) enabledTextColor;
@property (T@"NSColor",&,D,N) disabledTextColor;
@property (T{_NSRange=QQ},D,N) truncateInRange;
@property (TB,N,V_disableIntegralFrames) disableIntegralFrames;
@property (TB,N,V_autoSizeToFit) autoSizeToFit;
@property (TB,N,V_autoAdjustHeightToFit) autoAdjustHeightToFit;
@property (TB,N,V_drawGrayTextWhenDisabled) drawGrayTextWhenDisabled;
@property (TB,N,V_delayWindowOrderingOnClickThrough) delayWindowOrderingOnClickThrough;
@property (TB,D,N) centerVertically;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TTextField cellClass];

/* instance methods */
-[FI_TTextField initWithCoder:];
-[FI_TTextField initWithFrame:];
-[FI_TTextField awakeFromNib];
-[FI_TTextField initCommon];
-[FI_TTextField awakeCommon];
-[FI_TTextField dealloc];
-[FI_TTextField copyTextField];
-[FI_TTextField applySettingsFrom:];
-[FI_TTextField textAttributes];
-[FI_TTextField setControlSize:];
-[FI_TTextField controlSize];
-[FI_TTextField setMaxSize:];
-[FI_TTextField setMinSize:];
-[FI_TTextField idealSize];
-[FI_TTextField enabledTextColor];
-[FI_TTextField setEnabledTextColor:];
-[FI_TTextField disabledTextColor];
-[FI_TTextField setDisabledTextColor:];
-[FI_TTextField truncateInRange];
-[FI_TTextField setTruncateInRange:];
-[FI_TTextField setAutoSizeToFit:];
-[FI_TTextField setAutoAdjustHeightToFit:];
-[FI_TTextField centerVertically];
-[FI_TTextField setCenterVertically:];
-[FI_TTextField setSubpixelAntialiasing:];
-[FI_TTextField setEnabled:];
-[FI_TTextField setDrawGrayTextWhenDisabled:];
-[FI_TTextField setFrameOrigin:];
-[FI_TTextField setFrameSize:];
-[FI_TTextField setFormatter:];
-[FI_TTextField _setFormatter:];
-[FI_TTextField setStringValue:];
-[FI_TTextField _setStringValue:];
-[FI_TTextField setObjectValue:];
-[FI_TTextField setAttributedStringValue:];
-[FI_TTextField _setAttributedStringValue:];
-[FI_TTextField setFont:];
-[FI_TTextField sizeToFit];
-[FI_TTextField adjustHeightToFit];
-[FI_TTextField calcIdealSize];
-[FI_TTextField calcIdealSizeImpl];
-[FI_TTextField calcSizeToFit];
-[FI_TTextField calcHeightToFit:];
-[FI_TTextField shouldDelayWindowOrderingForEvent:];
-[FI_TTextField hasBestFitStringSelector];
-[FI_TTextField _updateBestFitStringInWidth:];
-[FI_TTextField setStringSet:extraContentInsets:];
-[FI_TTextField setAttributedStringSet:extraContentInsets:updateTextWithAttributedString:];
-[FI_TTextField _setBestFitAttributedString:];
-[FI_TTextField stringSelector:didChangeMinStringWidth:maxStringWidth:];
-[FI_TTextField intrinsicContentSize];
-[FI_TTextField hasBestFitFormatterSelector];
-[FI_TTextField _updateBestFitFormatterInWidth:];
-[FI_TTextField setSharedBestFitFormatterSelector:];
-[FI_TTextField setFormattersAndAttributes:extraContentInsets:];
-[FI_TTextField setFormatter:withAttributes:];
-[FI_TTextField setAccessibilityElement:];
-[FI_TTextField maxSize];
-[FI_TTextField minSize];
-[FI_TTextField idealSizeIsDirty];
-[FI_TTextField setIdealSizeIsDirty:];
-[FI_TTextField autoSizeToFit];
-[FI_TTextField autoAdjustHeightToFit];
-[FI_TTextField drawGrayTextWhenDisabled];
-[FI_TTextField delayWindowOrderingOnClickThrough];
-[FI_TTextField setDelayWindowOrderingOnClickThrough:];
-[FI_TTextField disableIntegralFrames];
-[FI_TTextField setDisableIntegralFrames:];

@end

@interface FI_TTextFieldWithoutFontSmoothingCell : FI_TTextCell

/* instance methods */
-[FI_TTextFieldWithoutFontSmoothingCell drawInteriorWithFrame:inView:];

@end

@interface FI_TTextView : NSTextView {
    /* instance variables */
    B _doesntAcceptFirstResponder;
}

/* instance methods */
-[FI_TTextView initWithCoder:];
-[FI_TTextView initWithFrame:];
-[FI_TTextView awakeFromNib];
-[FI_TTextView initCommon];
-[FI_TTextView awakeCommon];
-[FI_TTextView acceptsFirstResponder];
-[FI_TTextView becomeFirstResponder];
-[FI_TTextView setEditable:];

@end

@interface FI_TThumbnailImageRep : NSCGImageRep {
    /* instance variables */
    {TNSRef<FI_TInlinePreviewData, void>="fRef"@"FI_TInlinePreviewData"} _inlinePreviewData;
}

@property (Td,R,N) scaleFactor;
@property (T{CGRect={CGPoint=dd}{CGSize=dd}},D) contentRect;
@property (T@"NSDictionary",&,D) clientProperties;

/* instance methods */
-[FI_TThumbnailImageRep initWithCGImage:scaleFactor:];
-[FI_TThumbnailImageRep copyWithZone:];
-[FI_TThumbnailImageRep scaleFactor];
-[FI_TThumbnailImageRep contentRect];
-[FI_TThumbnailImageRep setContentRect:];
-[FI_TThumbnailImageRep clientProperties];
-[FI_TThumbnailImageRep setClientProperties:];

@end

@interface FI_TTitleAndValueView : FI_TUpdateLayerView {
    /* instance variables */
    {TNSRef<FI_TTextField, void>="fRef"@"FI_TTextField"} _titleField;
    {TNSRef<NSView, void>="fRef"@"NSView"} _valueView;
    {TNSRef<NSMutableArray<NSLayoutConstraint *>, void>="fRef"@"NSMutableArray"} _constraints;
    @"NSLayoutConstraint" _titleAndValueGapConstraint;
    d _titleAndValueGap;
    d _valueViewBottomInset;
    d _valueViewTopInset;
    B _loadedFromNib;
    B _allowWrappingTitle;
    @"NSView" _separatorView;
    d _maxTitleWidthPercentage;
}

@property (T@"FI_TTextField",&,D,N) titleField;
@property (T@"NSView",&,D,N) valueView;
@property (T@"NSView",&,N,V_separatorView) separatorView;
@property (Td,D,N) titleAndValueGap;
@property (Td,N,V_valueViewTopInset) valueViewTopInset;
@property (Td,N,V_valueViewBottomInset) valueViewBottomInset;
@property (Td,N,V_maxTitleWidthPercentage) maxTitleWidthPercentage;
@property (TB,N,V_allowWrappingTitle) allowWrappingTitle;

/* instance methods */
-[FI_TTitleAndValueView initCommon];
-[FI_TTitleAndValueView awakeFromNib];
-[FI_TTitleAndValueView titleField];
-[FI_TTitleAndValueView setTitleField:];
-[FI_TTitleAndValueView valueView];
-[FI_TTitleAndValueView setValueView:];
-[FI_TTitleAndValueView titleAndValueGap];
-[FI_TTitleAndValueView setMaxTitleWidthPercentage:];
-[FI_TTitleAndValueView setTitleAndValueGap:];
-[FI_TTitleAndValueView _updateInternalConstraints];
-[FI_TTitleAndValueView updateValueViewAXTitle];
-[FI_TTitleAndValueView valueViewTopInset];
-[FI_TTitleAndValueView setValueViewTopInset:];
-[FI_TTitleAndValueView valueViewBottomInset];
-[FI_TTitleAndValueView setValueViewBottomInset:];
-[FI_TTitleAndValueView separatorView];
-[FI_TTitleAndValueView setSeparatorView:];
-[FI_TTitleAndValueView maxTitleWidthPercentage];
-[FI_TTitleAndValueView allowWrappingTitle];
-[FI_TTitleAndValueView setAllowWrappingTitle:];

@end

@interface FI_TTouchBarAddTagsViewController : FI_TTouchBarScrollingStackViewController <TCoalescingNodeObserverProtocol> {
    /* instance variables */
    {function<void (FI_TTagInfo *, bool)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void (FI_TTagInfo *, bool)>}} _buttonAction;
    {map<TString, TNSRef<FI_TTouchBarTagButton, void>, std::__1::less<TString>, std::__1::allocator<std::__1::pair<const TString, TNSRef<FI_TTouchBarTagButton, void> > > >="__tree_"{__tree<std::__1::__value_type<TString, TNSRef<FI_TTouchBarTagButton, void> >, std::__1::__map_value_compare<TString, std::__1::__value_type<TString, TNSRef<FI_TTouchBarTagButton, void> >, std::__1::less<TString>, true>, std::__1::allocator<std::__1::__value_type<TString, TNSRef<FI_TTouchBarTagButton, void> > > >="__begin_node_"^{__tree_end_node<std::__1::__tree_node_base<void *> *>}"__pair1_"{__compressed_pair<std::__1::__tree_end_node<std::__1::__tree_node_base<void *> *>, std::__1::allocator<std::__1::__tree_node<std::__1::__value_type<TString, TNSRef<FI_TTouchBarTagButton, void> >, void *> > >="__value_"{__tree_end_node<std::__1::__tree_node_base<void *> *>="__left_"^{__tree_node_base<void *>}}}"__pair3_"{__compressed_pair<unsigned long, std::__1::__map_value_compare<TString, std::__1::__value_type<TString, TNSRef<FI_TTouchBarTagButton, void> >, std::__1::less<TString>, true> >="__value_"Q}}} _tagNameToButtonMap;
    {TNSWeakPtr<NSObject<TTouchBarTagsViewTagProviding>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakTagProvider;
    {shared_ptr<TCoalescingNodeObserverCocoaBridge>="__ptr_"^{TCoalescingNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _targetNodesObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _tagRegistryObserver;
    {TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}} _filterString;
}

@property (T@"NSObject<TTouchBarTagsViewTagProviding>",W,N) tagProvider;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TTouchBarAddTagsViewController sharedAddTagsViewController];
+[FI_TTouchBarAddTagsViewController tagButtonImageForTag:shouldDrawOutline:];
+[FI_TTouchBarAddTagsViewController depressedTagButtonImageForTag:];

/* instance methods */
-[FI_TTouchBarAddTagsViewController _init];
-[FI_TTouchBarAddTagsViewController setTargetNodes:];
-[FI_TTouchBarAddTagsViewController coalescingNodeObserver:bulkNodesChanged:];
-[FI_TTouchBarAddTagsViewController tagProvider];
-[FI_TTouchBarAddTagsViewController setTagProvider:];
-[FI_TTouchBarAddTagsViewController buttonAction];
-[FI_TTouchBarAddTagsViewController setButtonAction:];
-[FI_TTouchBarAddTagsViewController tagButtonWithTitle:image:];
-[FI_TTouchBarAddTagsViewController buttonForTag:];
-[FI_TTouchBarAddTagsViewController viewWillAppear];
-[FI_TTouchBarAddTagsViewController viewWillDisappear];
-[FI_TTouchBarAddTagsViewController reload];
-[FI_TTouchBarAddTagsViewController updateTagStates];
-[FI_TTouchBarAddTagsViewController updateTagButtons:];
-[FI_TTouchBarAddTagsViewController updateTag:button:tags:];
-[FI_TTouchBarAddTagsViewController setFilterString:];

@end

@interface FI_TTouchBarGoToViewController : FI_TTouchBarViewController <TMarkTornDown> {
    /* instance variables */
    {TNSWeakPtr<NSObject<TTouchBarGoToViewDelegate>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
    {TKeyValueBinder="fReceiverObj"@"NSObject""fReceiversBinding"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _goTouchBarButtonBinder;
    B tornDown;
}

@property (T@"NSObject<TTouchBarGoToViewDelegate>",W,D,N) delegate;
@property (TB,GisTornDown,VtornDown) tornDown;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TTouchBarGoToViewController aboutToTearDown];
-[FI_TTouchBarGoToViewController delegate];
-[FI_TTouchBarGoToViewController setDelegate:];
-[FI_TTouchBarGoToViewController reload];
-[FI_TTouchBarGoToViewController isTornDown];
-[FI_TTouchBarGoToViewController setTornDown:];

@end

@interface FI_TTouchBarScrollingStackViewController : FI_TTouchBarViewController {
    /* instance variables */
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _targetNodes;
    {CGPoint="x"d"y"d} _cachedScrollPosition;
}

/* instance methods */
-[FI_TTouchBarScrollingStackViewController initCommon];
-[FI_TTouchBarScrollingStackViewController makeTouchBarView];
-[FI_TTouchBarScrollingStackViewController targetNodes];
-[FI_TTouchBarScrollingStackViewController setTargetNodes:];
-[FI_TTouchBarScrollingStackViewController viewWillAppear];
-[FI_TTouchBarScrollingStackViewController viewWillDisappear];

@end

@interface FI_TTouchBarTagButton : FI_TButton

/* class methods */
+[FI_TTouchBarTagButton cellClass];

@end

@interface FI_TTouchBarTagButtonCell : NSButtonCell

/* instance methods */
-[FI_TTouchBarTagButtonCell titleSpacing];
-[FI_TTouchBarTagButtonCell cellSizeForBounds:];
-[FI_TTouchBarTagButtonCell titleRectForBounds:];

@end

@interface FI_TTouchBarViewController : FI_TViewController {
    /* instance variables */
    {TNSRef<NSStackView, void>="fRef"@"NSStackView"} _stackView;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _viewWillAppearCallback;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _viewWillDisappearCallback;
    {function<void ()>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void ()>}} _viewDidDisappearCallback;
}

@property (T@"NSStackView",R,&,D,N) stackView;

/* instance methods */
-[FI_TTouchBarViewController initCommon];
-[FI_TTouchBarViewController stackView];
-[FI_TTouchBarViewController makeTouchBarView];
-[FI_TTouchBarViewController viewWillAppearCallback];
-[FI_TTouchBarViewController setViewWillAppearCallback:];
-[FI_TTouchBarViewController viewWillDisappearCallback];
-[FI_TTouchBarViewController setViewWillDisappearCallback:];
-[FI_TTouchBarViewController viewDidDisappearCallback];
-[FI_TTouchBarViewController setViewDidDisappearCallback:];
-[FI_TTouchBarViewController reload];
-[FI_TTouchBarViewController viewWillAppear];
-[FI_TTouchBarViewController viewWillDisappear];
-[FI_TTouchBarViewController viewDidDisappear];

@end

@interface FI_TTrackingImageView : FI_TBasicImageView

/* instance methods */
-[FI_TTrackingImageView startTracking:options:userInfo:];
-[FI_TTrackingImageView stopTracking:];
-[FI_TTrackingImageView isTracking:];
-[FI_TTrackingImageView clearTracking];
-[FI_TTrackingImageView updateTrackingAreas];

@end

@interface FI_TTruncateInRangeTextCell : FI_TMarginedTextCell {
    /* instance variables */
    {_NSRange="location"Q"length"Q} _truncateInRange;
    B _hasCustomFallbackLineBreak;
    Q _customFallbackLineBreakMode;
}

@property (T{_NSRange=QQ},N,V_truncateInRange) truncateInRange;
@property (TB,R,N,V_hasCustomFallbackLineBreak) hasCustomFallbackLineBreak;

/* instance methods */
-[FI_TTruncateInRangeTextCell setTruncateInRange:];
-[FI_TTruncateInRangeTextCell drawInteriorWithFrame:inView:];
-[FI_TTruncateInRangeTextCell setCustomLineBreakFallbackMode:];
-[FI_TTruncateInRangeTextCell truncateInRange];
-[FI_TTruncateInRangeTextCell hasCustomFallbackLineBreak];

@end

@interface FI_TTwoButtonAlertSheetClient : NSObject <TStdAlertSheetClientProtocol> {
    /* instance variables */
    {function<void (long)>="__buf_"{type="__lx"[32C]}"__f_"^{__base<void (long)>}} _callback;
}

@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TTwoButtonAlertSheetClient clientWithCallback:];

/* instance methods */
-[FI_TTwoButtonAlertSheetClient initWithCallback:];
-[FI_TTwoButtonAlertSheetClient stdAlertSheetOKButtonPressed];
-[FI_TTwoButtonAlertSheetClient stdAlertSheetCancelButtonPressed];

@end

@interface FI_TUpdateLayerView : FI_TView

@property (T@"NSColor",&,D,N) backgroundColor;

/* instance methods */
-[FI_TUpdateLayerView initCommon];
-[FI_TUpdateLayerView wantsUpdateLayer];
-[FI_TUpdateLayerView setBackgroundColor:];
-[FI_TUpdateLayerView updateLayer];

@end

@interface FI_TUserDefaults : NSUserDefaults {
    /* instance variables */
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _prefsNeedToBeSyncedObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _showAllExtensionsObserver;
    {TNotificationCenterObserver="fObservedObject"@"NSObject""fNotificationName"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}"fFunctorGlue"{TNSRef<FI_TNotificationCenterObserverGlue, void>="fRef"@"FI_TNotificationCenterObserverGlue"}"fIsDistributedObserving"B} _forwardingDistributedObserver;
}

/* class methods */
+[FI_TUserDefaults standardUserDefaults];
+[FI_TUserDefaults userDefaults];
+[FI_TUserDefaults resetStandardUserDefaults];
+[FI_TUserDefaults resetUserDefaults];
+[FI_TUserDefaults objectForRegID:];
+[FI_TUserDefaults setObject:forRegID:];
+[FI_TUserDefaults removeObjectForRegID:];
+[FI_TUserDefaults regIDExists:];
+[FI_TUserDefaults boolForRegID:];
+[FI_TUserDefaults setBool:forRegID:];
+[FI_TUserDefaults floatForRegID:];
+[FI_TUserDefaults setFloat:forRegID:];
+[FI_TUserDefaults cgFloatForRegID:];
+[FI_TUserDefaults setCGFloat:forRegID:];
+[FI_TUserDefaults doubleForRegID:];
+[FI_TUserDefaults setDouble:forRegID:];
+[FI_TUserDefaults integerForRegID:];
+[FI_TUserDefaults setInteger:forRegID:];
+[FI_TUserDefaults sint64ForRegID:];
+[FI_TUserDefaults setSInt64:forRegID:];
+[FI_TUserDefaults fourCharCodeForRegID:];
+[FI_TUserDefaults setFourCharCode:forRegID:];
+[FI_TUserDefaults pointForRegID:];
+[FI_TUserDefaults setPoint:forRegID:];
+[FI_TUserDefaults sizeForRegID:];
+[FI_TUserDefaults setSize:forRegID:];
+[FI_TUserDefaults rectForRegID:];
+[FI_TUserDefaults setRect:forRegID:];
+[FI_TUserDefaults stringForRegID:];
+[FI_TUserDefaults setString:forRegID:];
+[FI_TUserDefaults arrayForRegID:];
+[FI_TUserDefaults setArray:forRegID:];
+[FI_TUserDefaults dictionaryForRegID:];
+[FI_TUserDefaults setDictionary:forRegID:];
+[FI_TUserDefaults showAllFiles];
+[FI_TUserDefaults _setShowAllFiles:];
+[FI_TUserDefaults setShowAllFiles:];
+[FI_TUserDefaults toggleShowAllFilesWithoutWritingPref];
+[FI_TUserDefaults showSystemFiles];
+[FI_TUserDefaults showAllExtensions];
+[FI_TUserDefaults setShowAllExtensions:];
+[FI_TUserDefaults sendRegIDChangedNotification:];
+[FI_TUserDefaults sendKeyChangedNotification:];
+[FI_TUserDefaults synchronize];

/* instance methods */
-[FI_TUserDefaults init];
-[FI_TUserDefaults preferencesNeedToBeSynced];
-[FI_TUserDefaults showAllExtensionsPrefsChangedByLaunchServices];
-[FI_TUserDefaults _finderObjectForKey:];
-[FI_TUserDefaults _finderSetObject:forKey:];
-[FI_TUserDefaults objectForKey:];
-[FI_TUserDefaults objectForRegID:];
-[FI_TUserDefaults setObject:forKey:];
-[FI_TUserDefaults setObject:forRegID:];
-[FI_TUserDefaults setObjectIfDifferent:forKey:];
-[FI_TUserDefaults removeObjectForKey:];
-[FI_TUserDefaults removeObjectForRegID:];
-[FI_TUserDefaults regIDExists:];
-[FI_TUserDefaults _boolForRegID:];
-[FI_TUserDefaults synchronize];

@end

@interface FI_TValidatingDateFormatter : NSDateFormatter {
    /* instance variables */
    {TNSRef<FI_TValidatingDateFormatter, void>="fRef"@"FI_TValidatingDateFormatter"} _timeOnlyFormatter;
}

/* instance methods */
-[FI_TValidatingDateFormatter _tracksCacheGenerationCount];
-[FI_TValidatingDateFormatter stringForObjectValue:];

@end

@interface FI_TValueConverter : NSObject

/* class methods */
+[FI_TValueConverter object:boolValue:];
+[FI_TValueConverter object:doubleValue:];
+[FI_TValueConverter object:floatValue:];
+[FI_TValueConverter object:cgFloatValue:];
+[FI_TValueConverter object:integerValue:];
+[FI_TValueConverter object:sint32Value:];
+[FI_TValueConverter object:sint64Value:];
+[FI_TValueConverter object:fourCharCodeValue:];
+[FI_TValueConverter object:sizeValue:];
+[FI_TValueConverter object:pointValue:];
+[FI_TValueConverter object:rectValue:];
+[FI_TValueConverter object:stringValue:];

@end

@interface FI_TView : NSView {
    /* instance variables */
    {CGSize="width"d"height"d} _maxSize;
    {CGSize="width"d"height"d} _minSize;
    c _isFlipped;
    c _isOpaque;
    B _delayWindowOrderingOnClickThrough;
    {TNSRef<NSColor, void>="fRef"@"NSColor"} _backgroundColor;
    @"NSObject<CAAnimationDelegate>" _animationDelegate;
    B _shouldBeVibrant;
}

@property (T{CGSize=dd},N,V_maxSize) maxSize;
@property (T{CGSize=dd},N,V_minSize) minSize;
@property (Tc,N,V_isFlipped) isFlipped;
@property (Tc,N,V_isOpaque) isOpaque;
@property (TB,N,V_delayWindowOrderingOnClickThrough) delayWindowOrderingOnClickThrough;
@property (T@"NSObject<CAAnimationDelegate>",W,N,V_animationDelegate) animationDelegate;
@property (TB,N,V_shouldBeVibrant) shouldBeVibrant;

/* class methods */
+[FI_TView notifyView:willMoveToWindow:];
+[FI_TView notifyViewDidMoveToWindow:];
+[FI_TView notifyView:willMoveToSuperview:];
+[FI_TView notifyViewDidMoveToSuperview:];
+[FI_TView notifyViewDidChangeBackingProperties:];

/* instance methods */
-[FI_TView initWithCoder:];
-[FI_TView initWithFrame:];
-[FI_TView initCommon];
-[FI_TView dealloc];
-[FI_TView setMaxSize:];
-[FI_TView setMinSize:];
-[FI_TView isFlipped];
-[FI_TView isOpaque];
-[FI_TView shouldDelayWindowOrderingForEvent:];
-[FI_TView backgroundColor];
-[FI_TView setBackgroundColor:];
-[FI_TView viewWillMoveToWindow:];
-[FI_TView viewDidMoveToWindow];
-[FI_TView viewWillMoveToSuperview:];
-[FI_TView viewDidMoveToSuperview];
-[FI_TView viewDidChangeBackingProperties];
-[FI_TView allowsVibrancy];
-[FI_TView configureAnimations:];
-[FI_TView setAnimationDelegate:];
-[FI_TView setWantsLayer:];
-[FI_TView setFrameSize:];
-[FI_TView setBoundsSize:];
-[FI_TView maxSize];
-[FI_TView minSize];
-[FI_TView setIsFlipped:];
-[FI_TView setIsOpaque:];
-[FI_TView delayWindowOrderingOnClickThrough];
-[FI_TView setDelayWindowOrderingOnClickThrough:];
-[FI_TView animationDelegate];
-[FI_TView shouldBeVibrant];
-[FI_TView setShouldBeVibrant:];

@end

@interface FI_TViewAnimationHelper : NSObject <CAAnimationDelegate> {
    /* instance variables */
    {TNSRef<NSView, void>="fRef"@"NSView"} _view;
    {TNSWeakPtr<NSObject<CAAnimationDelegate>, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakDelegate;
    B _origWantsLayers;
}

@property (T@"NSView",R,&,D) view;
@property (T@"NSObject<CAAnimationDelegate>",W,D) delegate;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* class methods */
+[FI_TViewAnimationHelper animationHelperWithView:];

/* instance methods */
-[FI_TViewAnimationHelper delegate];
-[FI_TViewAnimationHelper setDelegate:];
-[FI_TViewAnimationHelper configureAnimations:];
-[FI_TViewAnimationHelper view];
-[FI_TViewAnimationHelper setView:];
-[FI_TViewAnimationHelper animationDidStart:];
-[FI_TViewAnimationHelper animationDidStop:finished:];

@end

@interface FI_TViewBasedBrowserTableColumnViewController : FI_TBrowserTableColumnViewController {
    /* instance variables */
    @"NSLayoutGuide" _masterLayoutGuide;
    {TKeyValueObserver="fObserver"{TNSRef<FI_TKeyValueObserverGlue, void>="fRef"@"FI_TKeyValueObserverGlue"}"fObjectToObserve"@"NSObject""fArrayOfObjectsToObserve"@"NSArray""fIndexesOfObjectsToObserve"{TNSRef<NSIndexSet, void>="fRef"@"NSIndexSet"}"fKeyPathToObserve"{TString="fString"{TRef<const __CFString *, TRetainReleasePolicy<CFStringRef> >="fRef"^{__CFString}}}} _masterLayoutGuideFrameDidChangeObserver;
}

/* instance methods */
-[FI_TViewBasedBrowserTableColumnViewController loadView];
-[FI_TViewBasedBrowserTableColumnViewController viewDidLoad];
-[FI_TViewBasedBrowserTableColumnViewController nibBundle];
-[FI_TViewBasedBrowserTableColumnViewController tableView:isGroupRow:];
-[FI_TViewBasedBrowserTableColumnViewController tableView:shouldSelectRow:];
-[FI_TViewBasedBrowserTableColumnViewController tableView:viewForTableColumn:row:];
-[FI_TViewBasedBrowserTableColumnViewController tableView:rowViewForRow:];
-[FI_TViewBasedBrowserTableColumnViewController shouldAddColumnForSelection];

@end

@interface FI_TViewController : NSViewController {
    /* instance variables */
    B _callingLoadView;
    B _loadingFromNib;
    B _isViewLoaded;
}

@property (TB,R,V_isViewLoaded) isViewLoaded;

/* instance methods */
-[FI_TViewController initWithNibName:];
-[FI_TViewController initWithNibName:bundle:];
-[FI_TViewController initWithCoder:];
-[FI_TViewController initCommon];
-[FI_TViewController awakeFromNib];
-[FI_TViewController nibBundle];
-[FI_TViewController _viewControllerSupports10_10Features];
-[FI_TViewController menuWillOpen:];
-[FI_TViewController menuDidClose:];
-[FI_TViewController loadView];
-[FI_TViewController setView:];
-[FI_TViewController viewLoaded];
-[FI_TViewController viewNoLoad];
-[FI_TViewController applyExtraKeyboardShortcuts:];
-[FI_TViewController isViewLoaded];

@end

@interface FI_TViewGridLayoutController : FI_TGridLayoutController {
    /* instance variables */
    {TNSRef<FI_TViewGridLayoutControllerDelegate, void>="fRef"@"FI_TViewGridLayoutControllerDelegate"} _delegate;
}

@property (TB,D,N) layoutInRows;
@property (TB,D,N) isLTRLayout;

/* instance methods */
-[FI_TViewGridLayoutController init];
-[FI_TViewGridLayoutController delegate];
-[FI_TViewGridLayoutController setLayoutBounds:];
-[FI_TViewGridLayoutController setAnchoredCellFrame:];
-[FI_TViewGridLayoutController layoutInRows];
-[FI_TViewGridLayoutController setLayoutInRows:];
-[FI_TViewGridLayoutController isLTRLayout];
-[FI_TViewGridLayoutController setIsLTRLayout:];

@end

@interface FI_TViewGridLayoutControllerDelegate : NSObject <TGridLayoutControllerDelegate> {
    /* instance variables */
    {TSpinLock="fSpinLock"{os_unfair_lock_s="_os_unfair_lock_opaque"I}} _lock;
    {TNSRef<FI_TDesktopGridLayout, void>="fRef"@"FI_TDesktopGridLayout"} _gridLayout;
}

@property (TB,D,N) layoutInRows;
@property (TB,D,N) isLTRLayout;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TViewGridLayoutControllerDelegate init];
-[FI_TViewGridLayoutControllerDelegate setLayoutBounds:];
-[FI_TViewGridLayoutControllerDelegate setAnchoredCellFrame:];
-[FI_TViewGridLayoutControllerDelegate layoutInRows];
-[FI_TViewGridLayoutControllerDelegate layoutInRowsWhileLocked];
-[FI_TViewGridLayoutControllerDelegate setLayoutInRows:];
-[FI_TViewGridLayoutControllerDelegate isLTRLayout];
-[FI_TViewGridLayoutControllerDelegate isLTRLayoutWhileLocked];
-[FI_TViewGridLayoutControllerDelegate setIsLTRLayout:];
-[FI_TViewGridLayoutControllerDelegate invalidAnchorPoint];
-[FI_TViewGridLayoutControllerDelegate totalNumberOfGridSpots];
-[FI_TViewGridLayoutControllerDelegate anchorForIndex:offset:];
-[FI_TViewGridLayoutControllerDelegate gridLayoutForRect:];
-[FI_TViewGridLayoutControllerDelegate occupyGridSpots:];
-[FI_TViewGridLayoutControllerDelegate clearAllItemLocations];
-[FI_TViewGridLayoutControllerDelegate _totalNumberOfGridSpots];

@end

@interface FI_TViewOptionsSettingsController : NSObject {
    /* instance variables */
    {TNSRef<FI_TNodeViewSettings, void>="fRef"@"FI_TNodeViewSettings"} _targetedViewOptionsSettings;
    i _viewStyleForViewOptions;
    B _shouldShowLibraryFolderButton;
    B _shouldShowLibraryFolder;
}

@property (T@"FI_TNodeViewSettings",&,D,N) targetedViewOptionsSettings;
@property (Ti,N,V_viewStyleForViewOptions) viewStyleForViewOptions;
@property (TB,N,V_shouldShowLibraryFolderButton) shouldShowLibraryFolderButton;
@property (TB,N,V_shouldShowLibraryFolder) shouldShowLibraryFolder;
@property (TB,D,N) shouldShowPreviewPane;

/* class methods */
+[FI_TViewOptionsSettingsController tearDownSharedController];
+[FI_TViewOptionsSettingsController sharedController];

/* instance methods */
-[FI_TViewOptionsSettingsController _init];
-[FI_TViewOptionsSettingsController setViewStyleForViewOptions:];
-[FI_TViewOptionsSettingsController targetedViewOptionsSettings];
-[FI_TViewOptionsSettingsController setTargetedViewOptionsSettings:];
-[FI_TViewOptionsSettingsController setShouldShowLibraryFolder:];
-[FI_TViewOptionsSettingsController setShouldShowPreviewPane:];
-[FI_TViewOptionsSettingsController shouldShowPreviewPane];
-[FI_TViewOptionsSettingsController viewStyleForViewOptions];
-[FI_TViewOptionsSettingsController shouldShowLibraryFolderButton];
-[FI_TViewOptionsSettingsController setShouldShowLibraryFolderButton:];
-[FI_TViewOptionsSettingsController shouldShowLibraryFolder];

@end

@interface FI_TWindowHistory : NSObject <TNodeObserverProtocol> {
    /* instance variables */
    {TNSRef<NSMutableArray, void>="fRef"@"NSMutableArray"} _historyList;
    q _historyPosition;
    {shared_ptr<TNodeObserverCocoaBridge>="__ptr_"^{TNodeObserverCocoaBridge}"__cntrl_"^{__shared_weak_count}} _nodeObserver;
    {TNSWeakPtr<FI_TBrowserContainerController, void>="fWeakObject"{TNSRef<NSValue, void>="fRef"@"NSValue"}} _weakController;
}

@property (T@"FI_TBrowserContainerController",W,D) controller;
@property (TB,R,N) atBeginning;
@property (TB,R,N) atEnd;
@property (T@"FI_TWindowHistoryEntry",R,N) previous;
@property (T@"FI_TWindowHistoryEntry",R,N) next;
@property (Tq,N,V_historyPosition) historyPosition;
@property (Tq,R,N) entryCount;
@property (TQ,R) hash;
@property (T#,R) superclass;
@property (T@"NSString",R,C) description;
@property (T@"NSString",R,C) debugDescription;

/* instance methods */
-[FI_TWindowHistory initWithBrowserContainer:];
-[FI_TWindowHistory dealloc];
-[FI_TWindowHistory aboutToTearDown];
-[FI_TWindowHistory controller];
-[FI_TWindowHistory setController:];
-[FI_TWindowHistory entryCount];
-[FI_TWindowHistory entryAtPosition:];
-[FI_TWindowHistory removeEntry:];
-[FI_TWindowHistory endPosition];
-[FI_TWindowHistory atBeginning];
-[FI_TWindowHistory atEnd];
-[FI_TWindowHistory setHistoryPosition:];
-[FI_TWindowHistory previous];
-[FI_TWindowHistory next];
-[FI_TWindowHistory addToHistory:windowState:];
-[FI_TWindowHistory removeNodeFromHistory:];
-[FI_TWindowHistory stopObservingNodes:];
-[FI_TWindowHistory startObservingNodes:];
-[FI_TWindowHistory updateCurrentEntryWindowState:];
-[FI_TWindowHistory currentEntry];
-[FI_TWindowHistory nodeObserver:nodeDeleted:fromObservedNode:];
-[FI_TWindowHistory nodeObserver:nodeMoved:];
-[FI_TWindowHistory historyPosition];

@end

@interface FI_TWindowHistoryEntry : NSObject {
    /* instance variables */
    {TFENodeVector="__begin_"^{TFENode}"__end_"^{TFENode}"__end_cap_"{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >="__value_"^{TFENode}}} _targetPath;
    @"NSDictionary" _windowState;
    @"NSDictionary" _searchState;
}

@property (T{TFENodeVector=^{TFENode}^{TFENode}{__compressed_pair<TFENode *, std::__1::allocator<TFENode> >=^{TFENode}}},N,V_targetPath) targetPath;
@property (T@"NSDictionary",&,N,V_windowState) windowState;
@property (T@"NSDictionary",&,N,V_searchState) searchState;

/* class methods */
+[FI_TWindowHistoryEntry historyEntryForTargetPath:windowState:];

/* instance methods */
-[FI_TWindowHistoryEntry dealloc];
-[FI_TWindowHistoryEntry isValid];
-[FI_TWindowHistoryEntry targetPath];
-[FI_TWindowHistoryEntry setTargetPath:];
-[FI_TWindowHistoryEntry windowState];
-[FI_TWindowHistoryEntry setWindowState:];
-[FI_TWindowHistoryEntry searchState];
-[FI_TWindowHistoryEntry setSearchState:];

@end

@interface _FIBrowseBySizeView : NSView {
    /* instance variables */
    @"<_FIBrowseBySizeViewDelegate>" _delegate;
    @"FIBrowseBySizeGutsController" _controller;
}

@property (T@"FIBrowseBySizeGutsController",&,N,V_controller) controller;
@property (T@"<_FIBrowseBySizeViewDelegate>",V_delegate) delegate;
@property (T@"NSURL",&) directoryURL;
@property (T@"NSArray",C) excludedURLs;
@property (T@"NSArray",R) selectedURLs;
@property (TQ,R) trashSize;

/* class methods */
+[_FIBrowseBySizeView automaticallyRemoveOldTrashItems];
+[_FIBrowseBySizeView setAutomaticallyRemoveOldTrashItems:];

/* instance methods */
-[_FIBrowseBySizeView initCommon];
-[_FIBrowseBySizeView dealloc];
-[_FIBrowseBySizeView initWithFrame:];
-[_FIBrowseBySizeView activeContainer];
-[_FIBrowseBySizeView directoryURL];
-[_FIBrowseBySizeView setDirectoryURL:];
-[_FIBrowseBySizeView setExcludedURLs:];
-[_FIBrowseBySizeView excludedURLs];
-[_FIBrowseBySizeView selectedURLs];
-[_FIBrowseBySizeView trashSize];
-[_FIBrowseBySizeView revealSelectionInFinder:];
-[_FIBrowseBySizeView moveSelectionToTrash:];
-[_FIBrowseBySizeView emptyTrash:];
-[_FIBrowseBySizeView acceptsPreviewPanelControl:];
-[_FIBrowseBySizeView beginPreviewPanelControl:];
-[_FIBrowseBySizeView endPreviewPanelControl:];
-[_FIBrowseBySizeView delegate];
-[_FIBrowseBySizeView setDelegate:];
-[_FIBrowseBySizeView controller];
-[_FIBrowseBySizeView setController:];

@end

@interface FINode (FINodeAdditions) <QLPreviewItem, QLPreviewItemPrivate>

/* instance methods */
-[FINode  feNodeFollowingAliasChainAsyncWithTarget:allowInteraction:];
-[FINode  previewItemURL];
-[FINode  launchURL];
-[FINode  previewItemTitle];
-[FINode  previewItemDisplayName];
-[FINode  previewItemLocalizedDescription];
-[FINode  createImageForMaximumSize:options:];

@end

@interface NSLabelView (FI_NSLabelViewAdditions)

/* instance methods */
-[NSLabelView  numPartsFE_FI];
-[NSLabelView  diskLabelValuesFE_FI];
-[NSLabelView  setDiskLabelValuesFE_FI:];
-[NSLabelView  labelValueFE_FI];
-[NSLabelView  setLabelValueFE_FI:];

@end

